// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxTimers.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxSprite.h"
#include "gfx/GFxNumber.h"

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

// FUNCTION: 0x009CBE00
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

// FUNCTION: 0x009CBE70
void GASIntervalTimer::ClearTimeout(const GASFnCall &fn)
{
    GASIntervalTimer::ClearInterval(fn);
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

// Registers an interval timer for a function, or for a named method of an object or character, and returns its id.
// From src/ThirdParty_Scaleform/0x009CC4C0_FUN_009CC4C0.cpp
// FUNCTION: 0x009CC4C0
void GASIntervalTimer::SetInterval(const GASFnCall &fn)
{
    fn.Result->SetUndefined();
    if (fn.NArgs < 2)
        return;

    int firstArg = 1;
    GASIntervalTimer *timer;
    if (fn.Arg(0).IsFunction())
        timer = new GASIntervalTimer(fn.Arg(0).ToFunction(fn.Env), fn.Env->GetSC());
    else if (fn.Arg(0).IsObject())
    {
        timer = new GASIntervalTimer(fn.Arg(0).ToObject(fn.Env), fn.Arg(1).ToString(fn.Env));
        firstArg = 2;
    }
    else if (fn.Arg(0).IsCharacter())
    {
        timer = new GASIntervalTimer(fn.Arg(0).ToASCharacter(fn.Env), fn.Arg(1).ToString(fn.Env));
        firstArg = 2;
    }
    else
        return;

    int i = firstArg;
    if (fn.NArgs <= i)
    {
        delete timer;
        return;
    }
    if (GFxASCharacter *target = fn.Env->GetTarget())
        timer->LevelHandle = target->GetASRootMovie()->GetCharacterHandle();

    const GASValue &interval = fn.Arg(i);
    timer->Interval = static_cast<int>(interval.ToNumber(fn.Env));
    ++i;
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
