// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GRefCount.h"
#include "gfx/GFxStringHash.h"
#include "gfx/GFxResourceHandle.h"

typedef GFxStringHash<bool>::container NameFlagSet;
typedef GTL::ghash_node<GFxString, bool, GFxString::NoCaseHashFunctor> NameFlagNode;
typedef GFxStringHash<GFxResourceHandle>::container ResourceNameSet;
typedef GTL::ghash_node<GFxString, GFxResourceHandle, GFxString::NoCaseHashFunctor> ResourceNameNode;

ResourceNameNode& (ResourceNameNode::*EmitResourceNameAssignment)(const ResourceNameNode&) =
    &ResourceNameNode::operator=;

// FUNCTION: 0x00917520 std::ghash_node::operator=

// From src/ThirdParty_Scaleform/0x00918090_FUN_00918090.cpp
// FUNCTION: 0x00918090 std::ghash_set::find_index_core
template ptrdiff_t GTL::ghash_set<GFxString, GFxString::HashFunctor>::find_index_core<GFxString>(const GFxString&, size_t) const;

// From src/ThirdParty_Scaleform/0x00918A20_FUN_00918A20.cpp
// FUNCTION: 0x00918A20 std::ghash_set::find_index_core
template ptrdiff_t GFxStringHash<UInt>::container::find_index_core<GFxString::NoCaseKey>(const GFxString::NoCaseKey&, size_t) const;

// FUNCTION: 0x009191D0 std::ghash_set::set_raw_capacity
template void ResourceNameSet::set_raw_capacity(size_t);

// From src/ThirdParty_Scaleform/0x00919FA0_FUN_00919FA0.cpp
// FUNCTION: 0x00919FA0 GFxStringHash::get_CaseInsensitive
template bool GFxStringHash<UInt>::get_CaseInsensitive(const GFxString&, UInt*) const;

// FUNCTION: 0x0091A170 std::ghash_set::add
template void ResourceNameSet::add<ResourceNameNode>(const ResourceNameNode&, size_t);

// FUNCTION: 0x0091A470 std::ghash_set::add
template void GFxStringHash<UInt>::container::add<GTL::ghash_node<GFxString, UInt, GFxString::NoCaseHashFunctor> >(const GTL::ghash_node<GFxString, UInt, GFxString::NoCaseHashFunctor>&, size_t);

// FUNCTION: 0x0091A5F0 std::ghash_set::add
template void NameFlagSet::add<NameFlagNode>(const NameFlagNode&, size_t);

// From src/ThirdParty_Scaleform/0x0091AE40_FUN_0091AE40.cpp
// FUNCTION: 0x0091AE40 std::ghash_set::add
template void GTL::ghash_set<GFxString, GFxString::HashFunctor>::add<GFxString>(const GFxString&, size_t);

// FUNCTION: 0x0091B140 std::ghash_set::add
template void ResourceNameSet::add<ResourceNameNode::node_ref>(const ResourceNameNode::node_ref&, size_t);

// FUNCTION: 0x0091B2F0 std::ghash_set::add
template void GFxStringHash<UInt>::container::add<GTL::ghash_node<GFxString, UInt, GFxString::NoCaseHashFunctor>::node_ref>(const GTL::ghash_node<GFxString, UInt, GFxString::NoCaseHashFunctor>::node_ref&, size_t);

// FUNCTION: 0x0091B4B0 std::ghash_set::add
template void NameFlagSet::add<NameFlagNode::node_ref>(const NameFlagNode::node_ref&, size_t);

// FUNCTION: 0x0091D0D0 GFxStringHash::set_CaseInsensitive
template void GFxStringHash<GFxResourceHandle>::set_CaseInsensitive(const GFxString&, const GFxResourceHandle&);

// From src/ThirdParty_Scaleform/0x00924690_FUN_00924690.cpp
// FUNCTION: 0x00924690 std::ghash_set::find_index_core
template ptrdiff_t GFxStringHash<GPtr<GRefCountBaseImpl> >::container::find_index_core<GTL::ghash_node<GFxString, GPtr<GRefCountBaseImpl>, GFxString::NoCaseHashFunctor>::node_ref>(const GTL::ghash_node<GFxString, GPtr<GRefCountBaseImpl>, GFxString::NoCaseHashFunctor>::node_ref&, size_t) const;

// From src/ThirdParty_Scaleform/0x009247B0_FUN_009247B0.cpp
// FUNCTION: 0x009247B0 std::ghash_set::find_index_core
template ptrdiff_t GFxStringHash<GPtr<GRefCountBaseImpl> >::container::find_index_core<GFxString>(const GFxString&, size_t) const;
