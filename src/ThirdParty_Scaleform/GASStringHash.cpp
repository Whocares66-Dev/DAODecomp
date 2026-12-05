// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"

template __declspec(noinline) void GASStringHash<SByte>::container::check_expand();

template __declspec(noinline) void GASStringHash<GASFunctionRef>::container::check_expand();

// FUNCTION: 0x00934F30 std::ghash_set<GASFunctionRef>::add
template void GASStringHash<GASFunctionRef>::container::add<
    GTL::ghash_node<GASString, GASFunctionRef, GASStringHashFunctor> >(
    const GTL::ghash_node<GASString, GASFunctionRef, GASStringHashFunctor> &, size_t);

// From src/ThirdParty_Scaleform/0x009350E0_FUN_009350E0.cpp
// FUNCTION: 0x009350E0 std::ghash_set::find_index_core
template ptrdiff_t GASStringHash<GASFunctionRef>::container::find_index_core<GASString>(const GASString &,
                                                                                        size_t) const;

// FUNCTION: 0x009374A0 std::ghash_set<GASValue>::add
template void GASStringHash<GASValue>::container::add<GTL::ghash_node<GASString, GASValue, GASStringHashFunctor> >(
    const GTL::ghash_node<GASString, GASValue, GASStringHashFunctor> &, size_t);

// From src/ThirdParty_Scaleform/0x0097C110_FUN_0097C110.cpp
// FUNCTION: 0x0097C110 std::ghash_set<std::ghash_node<GASString,char,GASStringHashFunctor>,std::ghash_node<GASString,char,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,char,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,char,GASStringHashFunctor>,std::ghash_node<GASString,char,GASStringHashFunctor>::node_hashf> >::find_index_core<GASString::NoCaseKey>
template ptrdiff_t GASStringHash<SByte>::container::find_index_core<GASString::NoCaseKey>(const GASString::NoCaseKey &,
                                                                                          size_t) const;

// From src/ThirdParty_Scaleform/0x0097DA00_FUN_0097DA00.cpp
// FUNCTION: 0x0097DA00 std::ghash_set<std::ghash_node<GASString,char,GASStringHashFunctor>,std::ghash_node<GASString,char,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,char,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,char,GASStringHashFunctor>,std::ghash_node<GASString,char,GASStringHashFunctor>::node_hashf> >::add<std::ghash_node<GASString,char,GASStringHashFunctor> >
template void GASStringHash<SByte>::container::add<GTL::ghash_node<GASString, SByte, GASStringHashFunctor> >(
    const GTL::ghash_node<GASString, SByte, GASStringHashFunctor> &, size_t);

// From src/ThirdParty_Scaleform/0x0097E140_FUN_0097E140.cpp
// FUNCTION: 0x0097E140 GASStringHash::get_CaseInsensitive
template bool GASStringHash<SByte>::get_CaseInsensitive(const GASString &, SByte *) const;

// From src/ThirdParty_Scaleform/0x00938700_FUN_00938700.cpp
// FUNCTION: 0x00938700 GASStringHash<GASMember>::find_CaseInsensitive
template GASStringHash<GASMember>::iterator GASStringHash<GASMember>::find_CaseInsensitive(const GASString &);
