// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxResource.h"
#include "GFxResourceLib/ResourceSlot.h"

// From src/ThirdParty_Scaleform/0x0090B250_FUN_0090B250.cpp
// FUNCTION: 0x0090B250 std::ghash_set::find_index_core
template ptrdiff_t GTL::ghash_set<GFxResourceWeakLib::ResourceNode, GFxResourceWeakLib::ResourceNode::HashOp>::find_index_core<GFxResourceKey>(const GFxResourceKey&, size_t) const;

// From src/ThirdParty_Scaleform/0x0090B620_FUN_0090B620.cpp
// FUNCTION: 0x0090B620 std::ghash_set::add
template void GTL::ghash_set<GFxResource*, GFxResourceLib::GFxResourcePtrHashFunc, GFxResourceLib::GFxResourcePtrHashFunc, GTL::ghashset_entry<GFxResource*, GFxResourceLib::GFxResourcePtrHashFunc> >::add<GFxResource*>(GFxResource* const&, size_t);

// From src/ThirdParty_Scaleform/0x0090B720_FUN_0090B720.cpp
// FUNCTION: 0x0090B720 remove_alt
void GFxResourceWeakLib::UnpinResource(GFxResource* pres)
{
    pStrongLib->PinSet.remove(pres);
}

// From src/ThirdParty_Scaleform/0x0090B900_FUN_0090B900.cpp
// FUNCTION: 0x0090B900 std::ghash_set::set_raw_capacity
template void GTL::ghash_set<GFxResource*, GFxResourceLib::GFxResourcePtrHashFunc, GFxResourceLib::GFxResourcePtrHashFunc, GTL::ghashset_entry<GFxResource*, GFxResourceLib::GFxResourcePtrHashFunc> >::set_raw_capacity(size_t);

// From src/ThirdParty_Scaleform/0x0090BA30_FUN_0090BA30.cpp
// FUNCTION: 0x0090BA30 std::ghash_set::set_raw_capacity
template void GTL::ghash_set<GFxResourceWeakLib::ResourceNode, GFxResourceWeakLib::ResourceNode::HashOp>::set_raw_capacity(size_t);

// From src/ThirdParty_Scaleform/0x0090BC40_FUN_0090BC40.cpp
// FUNCTION: 0x0090BC40
void GFxResourceLib::ResourceSlot::Resolve(GFxResource* pres)
{
    GLock::Locker lock(&pLib->ResourceLock);

    pres->AddRef();
    pResource = pres;
    State = Resolve_Success;

    GFxResourceWeakLib::ResourceNode* pnode = pLib->Resources.get(Key);
    pnode->pResource = pres;
    pnode->Type = GFxResourceWeakLib::ResourceNode::Node_Resource;
    pres->SetOwnerResourceLib(pLib);

    ResolveComplete.SetEvent();
}
