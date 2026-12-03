// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxEvent.h"

// Looks up the event's handlers and invokes each one with the character as its receiver.
// From src/ThirdParty_Scaleform/0x0097E030_FUN_0097E030.cpp
// FUNCTION: 0x0097E030
bool GFxASCharacter::InvokeEventHandlers(GASEnvironment *penv, const GFxEventId &id)
{
    UInt32 keyBuf[sizeof(GFxEventId) / sizeof(UInt32)];
    GFxEventId &key = *reinterpret_cast<GFxEventId *>(keyBuf);
    UInt32 type = id.Id;
    if (type == GFxEventId::Event_KeyDown || type == GFxEventId::Event_KeyUp)
    {
        key.Id = type;
        key.WcharCode = 0;
        key.KeyCode = GFxKey::VoidSymbol;
        key.AsciiCode = 0;
        key.MouseIndex = 0xFF;
        key.RollOverCnt = 0;
        key.SpecialKeysState.States = 0;
    }
    else
    {
        key = id;
    }

    EventsArray *pevents = EventHandlers.get(key);
    if (pevents)
    {
        UPInt n = pevents->size();
        for (UPInt i = 0; i < n; ++i)
        {
            GASValue &fn = (*pevents)[i];
            GAS_Invoke(fn, 0, this, penv, 0, penv->GetTopIndex() + 1, 0);
        }
        return true;
    }
    return false;
}
