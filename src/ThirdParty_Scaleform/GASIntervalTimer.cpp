// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxTimers.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxSprite.h"
#include "gfx/GFxNumber.h"

// FUNCTION: 0x009CBD50 GASIntervalTimer::Start
void GASIntervalTimer::Start(GFxMovieRoot *proot)
{
    Float startTime = proot->GetTimer();
    InvokeTime = startTime + Interval * 0.001f;
}

// FUNCTION: 0x009CBD70 GASIntervalTimer::GetNextInterval
Float GASIntervalTimer::GetNextInterval(Float currentTime, Float frameTime) const
{
    int interval;
    if (Interval < frameTime * 1000 / 10)
        interval = int(frameTime * 1000.f / 10.f);
    else
        interval = Interval;
    if (interval == 0)
        return 0;
    return (int((currentTime - InvokeTime) * 1000.f + interval) / interval) * interval * 0.001f;
}

// FUNCTION: 0x009CBE00 GASIntervalTimer::ClearInterval
void GASIntervalTimer::ClearInterval(const GASFnCall &fn)
{
    if (fn.NArgs >= 1)
    {
        GFxMovieRoot *root = fn.Env->GetMovieRoot();
        GASNumber value = fn.Arg(0).ToNumber(fn.Env);
        if (!GASNumberUtil::IsNaN(value))
            root->ClearIntervalTimer(static_cast<int>(value));
    }
}

// FUNCTION: 0x009CBE70 GASIntervalTimer::ClearTimeout
void GASIntervalTimer::ClearTimeout(const GASFnCall &fn)
{
    GASIntervalTimer::ClearInterval(fn);
}

// FUNCTION: 0x009CBE80 GASIntervalTimer::GASIntervalTimer
GASIntervalTimer::GASIntervalTimer(const GASFunctionRef &function, GASStringContext *psc)
    : Function(function), MethodName(psc->GetBuiltin(GASBuiltin_empty_)), Interval(0), InvokeTime(0), Id(0),
      Active(true), Timeout(false)
{
}

// FUNCTION: 0x009CBEE0 GASIntervalTimer::GASIntervalTimer
GASIntervalTimer::GASIntervalTimer(GASObject *object, const GASString &methodName)
    : Object(object), MethodName(methodName), Interval(0), InvokeTime(0), Id(0), Active(true), Timeout(false)
{
}

// FUNCTION: 0x009CBF60 GASIntervalTimer::GASIntervalTimer
GASIntervalTimer::GASIntervalTimer(GFxASCharacter *character, const GASString &methodName)
    : Character(character), MethodName(methodName), Interval(0), InvokeTime(0), Id(0), Active(true), Timeout(false)
{
}

// Invokes a scheduled ActionScript interval/timeout timer and updates its next
// invoke time.
// FUNCTION: 0x009CBFE0
bool GASIntervalTimer::Invoke(GFxMovieRoot *proot, Float frameTime)
{
    if (!Active)
        return false;

    Float curTime = proot->GetTimer();
    bool rv = false;
    if (curTime >= InvokeTime)
    {
        GASFunctionRef func;
        GASObjectInterface *pthis = 0;
        GPtr<GASObject> obj;
        GPtr<GFxASCharacter> ch;
        GASEnvironment *penv = 0;
        if (!Function.IsNull())
        {
            func = Function;
        }
        else
        {
            if ((obj = GPtr<GASObject>(Object)))
            {
                pthis = obj;
            }
            else if ((ch = GPtr<GFxASCharacter>(Character)))
            {
                pthis = ch;
                penv = ch->GetASEnvironment();
            }
            if (pthis)
            {
                GASValue funcVal;
                if (pthis->GetMemberRaw(proot->GetLevelMovie(0)->GetASEnvironment()->GetSC(), MethodName, &funcVal))
                    func = funcVal.ToFunction(penv);
            }
        }
        if (!func.IsNull())
        {
            GASValue result;
            if (!penv)
            {
                if (LevelHandle)
                {
                    GPtr<GFxASCharacter> pchar = LevelHandle->ResolveCharacter(proot);
                    penv = pchar->GetASEnvironment();
                }
                if (!penv)
                    penv = proot->GetLevelMovie(0)->GetASEnvironment();
            }
            int nArgs = (int)Params.size();
            if (nArgs > 0)
            {
                for (int i = nArgs - 1; i >= 0; --i)
                    penv->Push(Params[i]);
            }
            func.Invoke(GASFnCall(&result, pthis, penv, nArgs, penv->GetTopIndex()));
            if (nArgs > 0)
                penv->Drop(nArgs);
        }
        if (Timeout)
            Active = false;
        else
        {
            Float nextInterval = GetNextInterval(curTime, frameTime);
            if (nextInterval > 0)
                InvokeTime += nextInterval;
            else
                InvokeTime = curTime;
        }
        rv = true;
    }
    return rv;
}

// FUNCTION: 0x009CC340
void GASIntervalTimer::SetTimeout(const GASFnCall &fn)
{
    fn.Result->SetUndefined();
    if (fn.NArgs >= 2 && fn.Arg(0).IsFunction())
    {
        GASIntervalTimer *timer = new GASIntervalTimer(fn.Arg(0).ToFunction(fn.Env), fn.Env->GetSC());
        if (GFxASCharacter *target = fn.Env->GetTarget())
            timer->LevelHandle = target->GetASRootMovie()->GetCharacterHandle();

        timer->Interval = static_cast<int>(fn.Arg(1).ToNumber(fn.Env));
        timer->Timeout = true;
        int i = 2;
        if (i < fn.NArgs)
        {
            GASValueArray &args = timer->Params;
            do
            {
                args.push_back(fn.Arg(i));
                ++i;
            } while (i < fn.NArgs);
        }
        GFxMovieRoot *root = fn.Env->GetMovieRoot();
        int id = root->AddIntervalTimer(timer);
        fn.Result->SetNumber(static_cast<GASNumber>(id));
        timer->Start(root);
    }
}

// FUNCTION: 0x009CC4C0 GASIntervalTimer::SetInterval
void GASIntervalTimer::SetInterval(const GASFnCall &fn)
{
    fn.Result->SetUndefined();
    if (fn.NArgs < 2)
        return;
    GASIntervalTimer *timer;
    int nextArg = 1;
    if (fn.Arg(0).IsFunction())
    {
        timer = new GASIntervalTimer(fn.Arg(0).ToFunction(fn.Env), fn.Env->GetSC());
    }
    else if (fn.Arg(0).IsObject())
    {
        timer = new GASIntervalTimer(fn.Arg(0).ToObject(fn.Env), fn.Arg(1).ToString(fn.Env));
        ++nextArg;
    }
    else if (fn.Arg(0).IsCharacter())
    {
        timer = new GASIntervalTimer(fn.Arg(0).ToASCharacter(fn.Env), fn.Arg(1).ToString(fn.Env));
        ++nextArg;
    }
    else
        return;

    if (fn.NArgs <= nextArg)
    {
        delete timer;
        return;
    }
    if (fn.Env->GetTarget())
        timer->LevelHandle = fn.Env->GetTarget()->GetASRootMovie()->GetCharacterHandle();
    timer->Interval = int(fn.Arg(nextArg++).ToNumber(fn.Env));
    for (int i = nextArg; i < fn.NArgs; ++i)
        timer->Params.push_back(fn.Arg(i));

    GFxMovieRoot *proot = fn.Env->GetMovieRoot();
    int id = proot->AddIntervalTimer(timer);
    fn.Result->SetNumber((GASNumber)id);
    timer->Start(proot);
}
