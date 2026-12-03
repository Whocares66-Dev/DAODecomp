#include "gfx/GFxButton.h"
#include "gfx/GFxInputEventsQueue.h"

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

// From src/ThirdParty_Scaleform/0x009516A0_FUN_009516A0.cpp
// FUNCTION: 0x009516A0
void GFxMouseState::UpdateState(const GFxInputEventsQueue::Entry *event)
{
    unk2C_4 = 1;
    UInt old = CurButtonsState;
    unsigned char &flagsByte = *reinterpret_cast<unsigned char *>(&CursorType + 1);
    unsigned char flags = *static_cast<volatile unsigned char *>(&flagsByte);
    PrevButtonsState = old;
    UInt16 mask = event->Mouse.Buttons;
    if (mask)
    {
        if (!(event->Mouse.Flags & GFxInputEventsQueue::Entry::MouseMove) &&
            (event->Mouse.Flags & GFxInputEventsQueue::Entry::MouseButtonUp) &&
            (_ReadWriteBarrier(), event->Mouse.Buttons))
            CurButtonsState = old & ~UInt(mask);
        else
            CurButtonsState = old | mask;
    }
    if ((int)event->Mouse.X == (int)LastPosition.x && (int)event->Mouse.Y == (int)LastPosition.y)
        flags &= ~8;
    else
        flags |= 8;
    flagsByte = flags;
    LastPosition = GPointF(event->Mouse.X, event->Mouse.Y);
}
