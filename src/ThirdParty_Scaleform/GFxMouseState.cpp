// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GRefCount.h"
#include "gfx/GFxInputEventsQueue.h"

class GFxASCharacter;

template <> __forceinline GWeakPtr<GFxASCharacter>::operator GPtr<GFxASCharacter>();

#include "gfx/GFxButton.h"

template <> __forceinline GWeakPtr<GFxASCharacter>::operator GPtr<GFxASCharacter>()
{
    CheckProxy();
    return GPtr<GFxASCharacter>(pObject);
}

// The entity under the mouse changed, or it is gone without having been cleared.
// FUNCTION: 0x0094F280
bool GFxMouseState::IsTopmostEntityChanged()
{
    GPtr<GFxASCharacter> curTopmost = TopmostEntity;
    GPtr<GFxASCharacter> prevTopmost = PrevTopmostEntity;
    return !(curTopmost == prevTopmost && (curTopmost || TopmostEntityIsNull) &&
             (prevTopmost || PrevTopmostEntityIsNull));
}

extern GPtr<GFxASCharacter> (GFxMouseState::*const EmitGFxMouseState_GetActiveEntity)() =
    &GFxMouseState::GetActiveEntity;

extern "C" void _ReadWriteBarrier(void);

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

// FUNCTION: 0x00952150
void GFxMouseState::SetActiveEntity(GFxASCharacter *pent)
{
    PrevTopmostEntity = TopmostEntity;
    PrevTopmostEntityIsNull = TopmostEntityIsNull;
    TopmostEntity = pent;
    TopmostEntityIsNull = (pent == 0);
}

#pragma intrinsic(_ReadWriteBarrier)

// FUNCTION: 0x0096EF20
inline __declspec(noinline) GPtr<GFxASCharacter> GFxMouseState::GetActiveEntity()
{
    return ActiveEntity;
}
