// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxTimers.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxSprite.h"

inline GASFnCall::~GASFnCall()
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
