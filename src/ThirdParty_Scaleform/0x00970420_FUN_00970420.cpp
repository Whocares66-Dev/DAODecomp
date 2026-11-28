// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxButtonCharacter.h"
#include "gfx/GFxAction.h"

// Returns GFxMouseCursorEvent::HAND if the button is enabled and its
// useHandCursor member is truthy, else ARROW.
// FUNCTION: 0x00970420
UInt __fastcall FUN_00970420(const GFxButtonCharacter *pthis)
{
    const GASEnvironment *penv = pthis->GetASEnvironment();
    GASValue val;
    if (penv && pthis->GetEnabled())
    {
        if (const_cast<GFxButtonCharacter *>(pthis)->GetMemberRaw(penv->GetSC(),
                                                                  penv->GetBuiltin(GASBuiltin_useHandCursor), &val))
        {
            if (val.ToBool(penv))
                return GFxMouseCursorEvent::HAND;
        }
    }
    return GFxMouseCursorEvent::ARROW;
}
