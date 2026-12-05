// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
// GFxSharedStateImpl is the SDK's class (gfx/GFxLoaderImpl.h): its constructor,
// destructor and the three state functions are inline members, emitted here by
// constructing one, as the engine's loader does.
#include "GFxLoader.h"
#include "gfx/GFxLoaderImpl.h"
#include <new>

// FUNCTION: 0x00914EF0 std::ghashset_cached_entry::clear

template <> void GTL::ghash_set<GFxSharedStateImpl::StatePtr, GFxSharedStateImpl::StatePtrHashOp>::check_expand();

// From src/ThirdParty_Scaleform/0x00914F10_FUN_00914F10.cpp
// FUNCTION: 0x00914F10 std::ghash_set::add
void EmitGFxSharedStateImplAdd(GFxSharedStateImpl *state, GFxState::StateType st, GFxState *pstate)
{
    state->GFxSharedStateImpl::SetState(st, pstate);
}

// FUNCTION: 0x009151B0 std::ghash_set::clear
template void GTL::ghash_set<GFxSharedStateImpl::StatePtr, GFxSharedStateImpl::StatePtrHashOp>::clear();

// FUNCTION: 0x00915200 std::ghash_set::set_raw_capacity
template void GTL::ghash_set<GFxSharedStateImpl::StatePtr, GFxSharedStateImpl::StatePtrHashOp>::set_raw_capacity(
    size_t);

// FUNCTION: 0x00915360 std::ghash_set::check_expand
template <>
inline __declspec(noinline) void GTL::ghash_set<GFxSharedStateImpl::StatePtr,
                                                GFxSharedStateImpl::StatePtrHashOp>::check_expand()
{
    if (pTable == NULL)
    {
        set_raw_capacity(GFC_HASH_MIN_SIZE);
    }
    else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
    {
        set_raw_capacity((pTable->SizeMask + 1) * 2);
    }
}

// FUNCTION: 0x009153A0 GFxSharedStateImpl::GFxSharedStateImpl

// FUNCTION: 0x00915420 [thunk]:GFxSharedStateImpl::`vector deleting destructor'

// FUNCTION: 0x00915430 [thunk]:GFxSharedStateImpl::`vector deleting destructor'

// FUNCTION: 0x00915440 std::ghash_set::find_index_core

// FUNCTION: 0x009154A0 std::ghash_set::find_index_core

// FUNCTION: 0x00915500 std::ghash_set::remove_alt

// FUNCTION: 0x009155A0 std::ghash_set::set

// FUNCTION: 0x00915610 GFxSharedStateImpl::SetState
// FUNCTION: 0x00915680 GFxSharedStateImpl::GetStateAddRef
// FUNCTION: 0x00915710 GFxSharedStateImpl::GetStatesAddRef
// FUNCTION: 0x009157D0 GFxSharedStateImpl::~GFxSharedStateImpl
GFxSharedStateImpl *EmitGFxSharedStateImpl(void *where, GFxSharedStateImpl *delegate)
{
    return ::new (where) GFxSharedStateImpl(delegate);
}
