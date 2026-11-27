// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
// GFxSharedStateImpl is the SDK's class (gfx/GFxLoaderImpl.h): its constructor, destructor and the three state
// functions are inline members, emitted here by constructing one, as the engine's loader does.
#include "GFxLoader.h"
#include "gfx/GFxLoaderImpl.h"
#include <new>

// FUNCTION: 0x009151B0 std::ghash_set::clear
template void GTL::ghash_set<GFxSharedStateImpl::StatePtr, GFxSharedStateImpl::StatePtrHashOp>::clear();

// FUNCTION: 0x00915200 std::ghash_set::set_raw_capacity
template void GTL::ghash_set<GFxSharedStateImpl::StatePtr, GFxSharedStateImpl::StatePtrHashOp>::set_raw_capacity(size_t);

// FUNCTION: 0x009153A0 GFxSharedStateImpl::GFxSharedStateImpl
// FUNCTION: 0x00915420 [thunk]:GFxSharedStateImpl::`vector deleting destructor'
// FUNCTION: 0x00915430 [thunk]:GFxSharedStateImpl::`vector deleting destructor'
// FUNCTION: 0x00915610 GFxSharedStateImpl::SetState
// FUNCTION: 0x00915680 GFxSharedStateImpl::GetStateAddRef
// FUNCTION: 0x00915710 GFxSharedStateImpl::GetStatesAddRef
// FUNCTION: 0x009157D0 GFxSharedStateImpl::~GFxSharedStateImpl
GFxSharedStateImpl* EmitGFxSharedStateImpl(void* where, GFxSharedStateImpl* delegate)
{
    return ::new(where) GFxSharedStateImpl(delegate);
}
