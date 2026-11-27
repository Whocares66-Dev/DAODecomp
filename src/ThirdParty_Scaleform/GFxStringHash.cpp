// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxStringHash.h"
#include "gfx/GFxResourceHandle.h"

typedef GFxStringHash<bool>::container NameFlagSet;
typedef GTL::ghash_node<GFxString, bool, GFxString::NoCaseHashFunctor> NameFlagNode;
typedef GFxStringHash<GFxResourceHandle>::container ResourceNameSet;
typedef GTL::ghash_node<GFxString, GFxResourceHandle, GFxString::NoCaseHashFunctor> ResourceNameNode;

ResourceNameNode& (ResourceNameNode::*EmitResourceNameAssignment)(const ResourceNameNode&) =
    &ResourceNameNode::operator=;

// FUNCTION: 0x00917520 std::ghash_node::operator=

// FUNCTION: 0x009191D0 std::ghash_set::set_raw_capacity
template void ResourceNameSet::set_raw_capacity(size_t);

// FUNCTION: 0x0091A170 std::ghash_set::add
template void ResourceNameSet::add<ResourceNameNode>(const ResourceNameNode&, size_t);

// FUNCTION: 0x0091A470 std::ghash_set::add
template void GFxStringHash<UInt>::container::add<GTL::ghash_node<GFxString, UInt, GFxString::NoCaseHashFunctor> >(const GTL::ghash_node<GFxString, UInt, GFxString::NoCaseHashFunctor>&, size_t);

// FUNCTION: 0x0091A5F0 std::ghash_set::add
template void NameFlagSet::add<NameFlagNode>(const NameFlagNode&, size_t);

// FUNCTION: 0x0091B140 std::ghash_set::add
template void ResourceNameSet::add<ResourceNameNode::node_ref>(const ResourceNameNode::node_ref&, size_t);

// FUNCTION: 0x0091B2F0 std::ghash_set::add
template void GFxStringHash<UInt>::container::add<GTL::ghash_node<GFxString, UInt, GFxString::NoCaseHashFunctor>::node_ref>(const GTL::ghash_node<GFxString, UInt, GFxString::NoCaseHashFunctor>::node_ref&, size_t);

// FUNCTION: 0x0091B4B0 std::ghash_set::add
template void NameFlagSet::add<NameFlagNode::node_ref>(const NameFlagNode::node_ref&, size_t);

// FUNCTION: 0x0091D0D0 GFxStringHash::set_CaseInsensitive
template void GFxStringHash<GFxResourceHandle>::set_CaseInsensitive(const GFxString&, const GFxResourceHandle&);
