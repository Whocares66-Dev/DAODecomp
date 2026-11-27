// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxResource.h"
#include "gfx/GFxString.h"
#include "gfx/GFxStringHash.h"
#include "gfx/GRefCount.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxFontResource.h"

template<> void GASStringHash<SByte>::container::clear();

// From src/ThirdParty_Scaleform/0x00918BE0_FUN_00918BE0.cpp
// FUNCTION: 0x00918BE0 std::ghash_set::clear
template void GTL::ghash<GFxResourceId, GFxString>::container::clear();

// From src/ThirdParty_Scaleform/0x00918EF0_FUN_00918EF0.cpp
// FUNCTION: 0x00918EF0 std::ghash_set::clear
template void GFxStringHash<UInt>::container::clear();

// From src/ThirdParty_Scaleform/0x00919500_FUN_00919500.cpp
// FUNCTION: 0x00919500 std::ghash_set::set_raw_capacity
template void GFxStringHash<UInt>::container::set_raw_capacity(size_t);

// From src/ThirdParty_Scaleform/0x00926310_FUN_00926310.cpp
// FUNCTION: 0x00926310 std::ghash_set::clear
template void GFxStringHash<GPtr<GRefCountBaseImpl> >::container::clear();

// From src/ThirdParty_Scaleform/0x00926410_FUN_00926410.cpp
// FUNCTION: 0x00926410 std::ghash_set::set_raw_capacity
template void GTL::ghash_uncached<GASBuiltinType, GPtr<GASObject> >::container::set_raw_capacity(size_t);

// The hash's owner is not identified; the instantiation is the one whose layout and calls the exe shows.
// GFxStringHash of a GPtr: replaces a key's value or inserts the pair.
// FUNCTION: 0x00928730 std::ghash_set::set
template void GFxStringHash<GPtr<GRefCountBaseImpl> >::container::set<GTL::ghash_node<GFxString, GPtr<GRefCountBaseImpl>, GFxString::NoCaseHashFunctor>::node_ref>(const GTL::ghash_node<GFxString, GPtr<GRefCountBaseImpl>, GFxString::NoCaseHashFunctor>::node_ref&);

// GASObject::MemberHash: steps an iterator to the next occupied entry.
// FUNCTION: 0x00933AC0 std::ghash_set::const_iterator::operator++
template void GASObject::MemberHash::container::const_iterator::operator++();

// The hash's owner is not identified; the instantiation is the one whose layout the exe shows (4-byte key and
// value, uncached entries, gfixed_size_hash). Finds a key and value pair's key in its chain.
// FUNCTION: 0x00936560 std::ghash_set::find_index_core
template ptrdiff_t GTL::ghash<UInt, UInt>::container::find_index_core<GTL::ghash_node<UInt, UInt,
GTL::gfixed_size_hash<UInt> >::node_ref>(const GTL::ghash_node<UInt, UInt, GTL::gfixed_size_hash<UInt> >::node_ref&,
size_t) const;

class GASEnvironmentAccess : public GASEnvironment
{
public:
    typedef RecursionGuardHash Hash;
    typedef RecursionDescr Descr;
};

template<> void GASEnvironmentAccess::Hash::container::set_raw_capacity(size_t);

// GASEnvironment::RecursionGuardHash (ghash_uncached<const void*, RecursionDescr, gidentity_hash<const void*>>): inserts an entry with its hash.
// FUNCTION: 0x00936910 std::ghash_set<std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >,std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >::node_hashf,std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >::node_althashf,std::ghashset_entry<std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >,std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >::node_hashf> >::add<std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> > >
template void GASEnvironmentAccess::Hash::container::add<
    GTL::ghash_node<const void*, GASEnvironmentAccess::Descr, GTL::gidentity_hash<const void*> >
>(const GTL::ghash_node<const void*, GASEnvironmentAccess::Descr, GTL::gidentity_hash<const void*> >&, size_t);

// GASGlobalContext::RegisteredClasses (GASStringHash<GASFunctionRef>): inserts a key and value with their hash.
// FUNCTION: 0x009372E0 std::ghash_set::add
template void GASStringHash<GASFunctionRef>::container::add<GTL::ghash_node<GASString, GASFunctionRef,
GASStringHashFunctor>::node_ref>(const GTL::ghash_node<GASString, GASFunctionRef, GASStringHashFunctor>::node_ref&,
size_t);

// GASStringHash<GASValue> (GASLocalFrame::Variables's type): inserts a key and value with their hash.
// FUNCTION: 0x009388A0 std::ghash_set::add
template void GASStringHash<GASValue>::container::add<GTL::ghash_node<GASString, GASValue,
GASStringHashFunctor>::node_ref>(const GTL::ghash_node<GASString, GASValue, GASStringHashFunctor>::node_ref&, size_t);

// From src/ThirdParty_Scaleform/0x009616A0_FUN_009616A0.cpp
// FUNCTION: 0x009616A0 std::ghash_set::set_raw_capacity
template void GTL::ghash<GFxFontData::KerningPair, Float>::container::set_raw_capacity(size_t);

// From src/ThirdParty_Scaleform/0x0097E1A0_FUN_0097E1A0.cpp
// FUNCTION: 0x0097E1A0 std::ghash_set::set_raw_capacity
template void GASStringHash<SByte>::container::set_raw_capacity(size_t);
