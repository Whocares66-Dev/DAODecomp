// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxLoaderImpl.h"

template __declspec(noinline) void GTL::ghash_set<GFxSharedStateImpl::StatePtr,
                                                  GFxSharedStateImpl::StatePtrHashOp>::check_expand();

// From src/ThirdParty_Scaleform/0x00914F10_FUN_00914F10.cpp
// FUNCTION: 0x00914F10 std::ghash_set::add
void EmitGFxSharedStateImplAdd(GFxSharedStateImpl *state, GFxState::StateType st, GFxState *pstate)
{
    state->GFxSharedStateImpl::SetState(st, pstate);
}
