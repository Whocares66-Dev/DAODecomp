// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxCharacter.h"

// Calls the watchpoint callback registered for prop with (prop, oldValue, newVal, userData) and returns its result.
// From src/ThirdParty_Scaleform/0x0099D3C0_FUN_0099D3C0.cpp
// FUNCTION: 0x0099D3C0
bool GASObject::InvokeWatchpoint(GASEnvironment *penv, const GASString &prop, const GASValue &newVal,
                                 GASValue *resultVal)
{
    GASValue oldVal;
    GetMember(penv, prop, &oldVal);
    GASValue result;
    const Watchpoint *wp = pWatchpoints->get_CaseCheck(prop, penv->IsCaseSensitive());
    if (wp && pWatchpoints && penv)
    {
        penv->Push(wp->UserData);
        penv->Push(newVal);
        penv->Push(oldVal);
        penv->Push(GASValue(prop));
        GPtr<GFxASCharacter> ch = GetASCharacter();
        GASObjectInterface *pthis;
        if (ch)
            pthis = ch;
        else
            pthis = this;
        wp->Callback.Invoke(GASFnCall(&result, pthis, penv, 4, penv->GetTopIndex()));
        penv->Drop(4);
        *resultVal = result;
        return true;
    }
    return false;
}
