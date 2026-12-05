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

// FUNCTION: 0x0096EF20
inline __declspec(noinline) GPtr<GFxASCharacter> GFxMouseState::GetActiveEntity()
{
    return ActiveEntity;
}

extern GPtr<GFxASCharacter> (GFxMouseState::*const EmitGFxMouseState_GetActiveEntity)() =
    &GFxMouseState::GetActiveEntity;

// The entity under the mouse changed, or it is gone without having been cleared.
// FUNCTION: 0x0094F280
bool GFxMouseState::IsTopmostEntityChanged()
{
    GPtr<GFxASCharacter> curTopmost = TopmostEntity;
    GPtr<GFxASCharacter> prevTopmost = PrevTopmostEntity;
    return !(curTopmost == prevTopmost && (curTopmost || TopmostEntityIsNull) &&
             (prevTopmost || PrevTopmostEntityIsNull));
}

// FUNCTION: 0x00952150
void GFxMouseState::SetActiveEntity(GFxASCharacter *pent)
{
    PrevTopmostEntity = TopmostEntity;
    PrevTopmostEntityIsNull = TopmostEntityIsNull;
    TopmostEntity = pent;
    TopmostEntityIsNull = (pent == 0);
}
