// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GRefCount.h"
#include "gfx/GFxStringHash.h"
#include "gfx/GFxResourceHandle.h"

typedef GFxStringHash<bool>::container NameFlagSet;

typedef GTL::ghash_node<GFxString, bool, GFxString::NoCaseHashFunctor> NameFlagNode;

typedef GFxStringHash<GFxResourceHandle>::container ResourceNameSet;

typedef GTL::ghash_node<GFxString, GFxResourceHandle, GFxString::NoCaseHashFunctor> ResourceNameNode;

ResourceNameNode &(ResourceNameNode::*EmitResourceNameAssignment())(const ResourceNameNode &)
{
    return &ResourceNameNode::operator=;
}

template <>
template <>
void GTL::ghash_set<GFxString, GFxString::NoCaseHashFunctor>::add<GFxString>(const GFxString &value);

// FUNCTION: 0x009174D0 std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::operator=

// FUNCTION: 0x00917520 std::ghash_node::operator=

// FUNCTION: 0x00918000 std::ghash_set<std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_hashf,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_hashf> >::const_iterator::operator==

// From src/ThirdParty_Scaleform/0x00918090_FUN_00918090.cpp
// FUNCTION: 0x00918090 std::ghash_set::find_index_core
template ptrdiff_t GTL::ghash_set<GFxString, GFxString::NoCaseHashFunctor>::find_index_core<GFxString>(
    const GFxString &, size_t) const;

// FUNCTION: 0x00918110 std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>

// FUNCTION: 0x00918890 std::ghashset_entry<std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>::node_hashf>::ghashset_entry<std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>::node_hashf>

// FUNCTION: 0x009188C0 std::ghashset_entry<std::ghash_node<GFxString,bool,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,bool,GFxString::NoCaseHashFunctor>::node_hashf>::ghashset_entry<std::ghash_node<GFxString,bool,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,bool,GFxString::NoCaseHashFunctor>::node_hashf>

// FUNCTION: 0x00918960 std::ghash_set<std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_hashf,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_hashf> >::find_index_core<GFxString::NoCaseKey>

// From src/ThirdParty_Scaleform/0x00918A20_FUN_00918A20.cpp
// FUNCTION: 0x00918A20 std::ghash_set::find_index_core
template ptrdiff_t GFxStringHash<UInt>::container::find_index_core<GFxString::NoCaseKey>(const GFxString::NoCaseKey &,
                                                                                         size_t) const;

// FUNCTION: 0x00918E70 std::ghash_set<GFxString,GFxResourceHandle>::clear
template void ResourceNameSet::clear();

// FUNCTION: 0x00918F60 std::ghash_set<GFxString,GFxResourceHandle>::find_alt<GFxString::NoCaseKey>
template ResourceNameSet::iterator ResourceNameSet::find_alt<GFxString::NoCaseKey>(const GFxString::NoCaseKey &);

// FUNCTION: 0x00919010 std::ghash_set<GFxString,unsigned int>::find_alt<GFxString::NoCaseKey>
template GFxStringHash<UInt>::container::iterator GFxStringHash<UInt>::container::find_alt<GFxString::NoCaseKey>(
    const GFxString::NoCaseKey &);

// FUNCTION: 0x009191D0 std::ghash_set::set_raw_capacity
template void ResourceNameSet::set_raw_capacity(size_t);

// FUNCTION: 0x00919680 std::ghash_set<GFxString,GFxString::NoCaseHashFunctor,std::ghashset_cached_entry<GFxString,GFxString::NoCaseHashFunctor> >::set_raw_capacity
template void GTL::ghash_set<GFxString, GFxString::NoCaseHashFunctor>::set_raw_capacity(size_t);

// FUNCTION: 0x009197F0 std::ghash_set<GFxString,bool>::set_raw_capacity
template void NameFlagSet::set_raw_capacity(size_t);

// From src/ThirdParty_Scaleform/0x00919FA0_FUN_00919FA0.cpp
// FUNCTION: 0x00919FA0 GFxStringHash::get_CaseInsensitive
template bool GFxStringHash<UInt>::get_CaseInsensitive(const GFxString &, UInt *) const;

// FUNCTION: 0x0091A170 std::ghash_set::add
template void ResourceNameSet::add<ResourceNameNode>(const ResourceNameNode &, size_t);

// FUNCTION: 0x0091A470 std::ghash_set<GFxString,unsigned int>::add
template void GFxStringHash<UInt>::container::add<GTL::ghash_node<GFxString, UInt, GFxString::NoCaseHashFunctor> >(
    const GTL::ghash_node<GFxString, UInt, GFxString::NoCaseHashFunctor> &, size_t);

void (GTL::ghash_set<GFxString, GFxString::NoCaseHashFunctor>::*EmitGFxStringNoCaseSetAdd())(const GFxString &)
{
    return &GTL::ghash_set<GFxString, GFxString::NoCaseHashFunctor>::add<GFxString>;
}

// FUNCTION: 0x0091A5F0 std::ghash_set<GFxString,bool>::add
template void NameFlagSet::add<NameFlagNode>(const NameFlagNode &, size_t);

// From src/ThirdParty_Scaleform/0x0091AE40_FUN_0091AE40.cpp
// FUNCTION: 0x0091AE40 std::ghash_set::add
template void GTL::ghash_set<GFxString, GFxString::NoCaseHashFunctor>::add<GFxString>(const GFxString &, size_t);

// FUNCTION: 0x0091B140 std::ghash_set::add
template void ResourceNameSet::add<ResourceNameNode::node_ref>(const ResourceNameNode::node_ref &, size_t);

// FUNCTION: 0x0091B2F0 std::ghash_set::add
template void GFxStringHash<UInt>::container::add<
    GTL::ghash_node<GFxString, UInt, GFxString::NoCaseHashFunctor>::node_ref>(
    const GTL::ghash_node<GFxString, UInt, GFxString::NoCaseHashFunctor>::node_ref &, size_t);

// FUNCTION: 0x0091B4B0 std::ghash_set<GFxString,bool>::add
template void NameFlagSet::add<NameFlagNode::node_ref>(const NameFlagNode::node_ref &, size_t);

// FUNCTION: 0x0091B670
template <>
template <>
inline __declspec(noinline) void GTL::ghash_set<GFxString, GFxString::NoCaseHashFunctor>::add<GFxString>(
    const GFxString &value)
{
    add(value, GFxString::NoCaseHashFunctor()(value));
}

// FUNCTION: 0x0091D0D0 GFxStringHash::set_CaseInsensitive
template void GFxStringHash<GFxResourceHandle>::set_CaseInsensitive(const GFxString &, const GFxResourceHandle &);

// FUNCTION: 0x0091D190 GFxStringHash<unsigned int>::set_CaseInsensitive
template void GFxStringHash<UInt>::set_CaseInsensitive(const GFxString &, const UInt &);

// FUNCTION: 0x0091D220 GFxStringHash<bool>::set_CaseInsensitive
template void GFxStringHash<bool>::set_CaseInsensitive(const GFxString &, const bool &);

// From src/ThirdParty_Scaleform/0x00924690_FUN_00924690.cpp
// FUNCTION: 0x00924690 std::ghash_set<GFxString,GPtr<GRefCountBaseImpl> >::find_index_core<std::ghash_node<GFxString,GPtr<GRefCountBaseImpl>,GFxString::NoCaseHashFunctor>::node_ref>
template ptrdiff_t GFxStringHash<GPtr<GRefCountBaseImpl> >::container::find_index_core<
    GTL::ghash_node<GFxString, GPtr<GRefCountBaseImpl>, GFxString::NoCaseHashFunctor>::node_ref>(
    const GTL::ghash_node<GFxString, GPtr<GRefCountBaseImpl>, GFxString::NoCaseHashFunctor>::node_ref &, size_t) const;

// From src/ThirdParty_Scaleform/0x009247B0_FUN_009247B0.cpp
// FUNCTION: 0x009247B0 std::ghash_set<GFxString,GPtr<GRefCountBaseImpl> >::find_index_core<GFxString>
template ptrdiff_t GFxStringHash<GPtr<GRefCountBaseImpl> >::container::find_index_core<GFxString>(const GFxString &,
                                                                                                  size_t) const;

// FUNCTION: 0x009252F0 std::ghash_set<GFxString,GPtr<GRefCountBaseImpl> >::remove_alt
template void GFxStringHash<GPtr<GRefCountBaseImpl> >::container::remove_alt<GFxString>(const GFxString &);

// FUNCTION: 0x00926EC0 std::ghash<GFxString,GPtr<GRefCountBaseImpl> >::get
template GPtr<GRefCountBaseImpl> *GTL::ghash<GFxString, GPtr<GRefCountBaseImpl>, GFxString::NoCaseHashFunctor>::get(
    const GFxString &);

// FUNCTION: 0x00926F50 std::ghash_set<GFxString,GPtr<GRefCountBaseImpl> >::set_raw_capacity
template void GFxStringHash<GPtr<GRefCountBaseImpl> >::container::set_raw_capacity(size_t);

// FUNCTION: 0x00918EF0 std::ghash_set::clear
