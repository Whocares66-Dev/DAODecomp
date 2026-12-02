// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GRefCount.h"

class GFxASCharacter;
template <> __forceinline GWeakPtr<GFxASCharacter>::operator GPtr<GFxASCharacter>();

#include "gfx/GFxButton.h"

template <> __forceinline GWeakPtr<GFxASCharacter>::operator GPtr<GFxASCharacter>()
{
    CheckProxy();
    return GPtr<GFxASCharacter>(pObject);
}

// From src/ThirdParty_Scaleform/0x00951670_GFxMouseState_GFxMouseState.cpp
// FUNCTION: 0x00951670
GFxMouseState::GFxMouseState()
{
    LastPosition.y = 0.0f;
    LastPosition.x = 0.0f;
    TopmostEntityIsNull = 0;
    PrevTopmostEntityIsNull = 0;
    MouseInsideEntityLast = 0;
    unk2C_3 = 0;
    unk2C_4 = 0;
    unk28 = 0;
    PrevButtonsState = 0;
    CurButtonsState = 0;
}

// FUNCTION: 0x0096EF20
GPtr<GFxASCharacter> GFxMouseState::GetActiveEntity()
{
    return ActiveEntity;
}

// FUNCTION: 0x00952150
void GFxMouseState::SetActiveEntity(GFxASCharacter *pent)
{
    PrevTopmostEntity = TopmostEntity;
    PrevTopmostEntityIsNull = TopmostEntityIsNull;
    TopmostEntity = pent;
    TopmostEntityIsNull = (pent == 0);
}

// The entity under the mouse changed, or it is gone without having been cleared.
// FUNCTION: 0x0094F280
bool GFxMouseState::IsTopmostEntityChanged()
{
    GPtr<GFxASCharacter> curTopmost = TopmostEntity;
    GPtr<GFxASCharacter> prevTopmost = PrevTopmostEntity;
    return !(curTopmost == prevTopmost && (curTopmost || TopmostEntityIsNull) && (prevTopmost || PrevTopmostEntityIsNull));
}
