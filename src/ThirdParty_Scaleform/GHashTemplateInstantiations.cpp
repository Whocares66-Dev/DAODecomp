// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxFontCacheManager.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxResource.h"
#include "gfx/GFxString.h"
#include "gfx/GFxStringHash.h"
#include "gfx/GRefCount.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxFontResource.h"

typedef GTL::ghash_set_uncached<void *, GTL::gidentity_hash<void *> > HashSet8;

template <>
template <>
void GTL::ghash_identity<UInt16, UInt16>::container::add<
    GTL::ghash_node<UInt16, UInt16, GTL::gidentity_hash<UInt16> > >(
    const GTL::ghash_node<UInt16, UInt16, GTL::gidentity_hash<UInt16> > &);

template <> void GASStringHash<SByte>::container::clear();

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

// The hash's owner is not identified; the instantiation is the one whose layout
// and calls the exe shows. GFxStringHash of a GPtr: replaces a key's value or
// inserts the pair.
// FUNCTION: 0x00928730 std::ghash_set::set
template void GFxStringHash<GPtr<GRefCountBaseImpl> >::container::set<
    GTL::ghash_node<GFxString, GPtr<GRefCountBaseImpl>, GFxString::NoCaseHashFunctor>::node_ref>(
    const GTL::ghash_node<GFxString, GPtr<GRefCountBaseImpl>, GFxString::NoCaseHashFunctor>::node_ref &);

// The prototype table (GASBuiltinType to GPtr<GASObject>): inserts a key and
// value with their hash.
// FUNCTION: 0x00927B10 std::ghash_set::add
template void GTL::ghash_uncached<GASBuiltinType, GPtr<GASObject> >::container::add<
    GTL::ghash_node<GASBuiltinType, GPtr<GASObject>, GTL::gfixed_size_hash<GASBuiltinType> >::node_ref>(
    const GTL::ghash_node<GASBuiltinType, GPtr<GASObject>, GTL::gfixed_size_hash<GASBuiltinType> >::node_ref &, size_t);

// GASObject::MemberHash: steps an iterator to the next occupied entry.
// FUNCTION: 0x00933AC0 std::ghash_set::const_iterator::operator++
template void GASObject::MemberHash::container::const_iterator::operator++();

// The hash's owner is not identified; the instantiation is the one whose layout
// the exe shows (4-byte key and value, uncached entries, gfixed_size_hash).
// Finds a key and value pair's key in its chain.
// FUNCTION: 0x00936560 std::ghash_set::find_index_core
template ptrdiff_t GTL::ghash<UInt, UInt>::container::find_index_core<
    GTL::ghash_node<UInt, UInt, GTL::gfixed_size_hash<UInt> >::node_ref>(
    const GTL::ghash_node<UInt, UInt, GTL::gfixed_size_hash<UInt> >::node_ref &, size_t) const;

class GASEnvironmentAccess : public GASEnvironment
{
  public:
    typedef RecursionGuardHash Hash;
    typedef RecursionDescr Descr;
};

template <> void GASEnvironmentAccess::Hash::container::set_raw_capacity(size_t);

// GASEnvironment::RecursionGuardHash (ghash_uncached<const void*,
// RecursionDescr, gidentity_hash<const void*>>): inserts an entry with its
// hash.
// FUNCTION: 0x00936910 std::ghash_set<std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >,std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >::node_hashf,std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >::node_althashf,std::ghashset_entry<std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >,std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >::node_hashf> >::add<std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> > >
template void GASEnvironmentAccess::Hash::container::add<
    GTL::ghash_node<const void *, GASEnvironmentAccess::Descr, GTL::gidentity_hash<const void *> > >(
    const GTL::ghash_node<const void *, GASEnvironmentAccess::Descr, GTL::gidentity_hash<const void *> > &, size_t);

// GASGlobalContext::RegisteredClasses (GASStringHash<GASFunctionRef>): inserts
// a key and value with their hash.
// FUNCTION: 0x009372E0 std::ghash_set::add
template void GASStringHash<GASFunctionRef>::container::add<
    GTL::ghash_node<GASString, GASFunctionRef, GASStringHashFunctor>::node_ref>(
    const GTL::ghash_node<GASString, GASFunctionRef, GASStringHashFunctor>::node_ref &, size_t);

// GASStringHash<GASValue> (GASLocalFrame::Variables's type): inserts a key and
// value with their hash.
// FUNCTION: 0x009388A0 std::ghash_set::add
template void GASStringHash<GASValue>::container::add<
    GTL::ghash_node<GASString, GASValue, GASStringHashFunctor>::node_ref>(
    const GTL::ghash_node<GASString, GASValue, GASStringHashFunctor>::node_ref &, size_t);

// GFxMovieRoot's invoke aliases (GASStringHash<InvokeAliasInfo>): inserts a
// key and value with their hash; a new entry is built from the pair.
// FUNCTION: 0x00958600 std::ghash_set::add
// FUNCTION: 0x00953840 std::ghashset_entry::ghashset_entry
template void GASStringHash<GFxMovieRoot::InvokeAliasInfo>::container::add<
    GTL::ghash_node<GASString, GFxMovieRoot::InvokeAliasInfo, GASStringHashFunctor>::node_ref>(
    const GTL::ghash_node<GASString, GFxMovieRoot::InvokeAliasInfo, GASStringHashFunctor>::node_ref &, size_t);

// From src/ThirdParty_Scaleform/0x00961140_FUN_00961140.cpp
// FUNCTION: 0x00961140 std::ghash_set::begin
template HashSet8::const_iterator HashSet8::base_class::begin() const;

// From src/ThirdParty_Scaleform/0x009616A0_FUN_009616A0.cpp
// FUNCTION: 0x009616A0 std::ghash_set::set_raw_capacity
template void GTL::ghash<GFxFontData::KerningPair, Float>::container::set_raw_capacity(size_t);

// From src/ThirdParty_Scaleform/0x009618A0_FUN_009618A0.cpp
// FUNCTION: 0x009618A0 std::ghash_set<std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >,std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >::node_hashf,std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >::node_althashf,std::ghashset_entry<std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >,std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >::node_hashf> >::add<std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> > >
template void GTL::ghash_identity<UInt16, UInt16>::container::add<
    GTL::ghash_node<UInt16, UInt16, GTL::gidentity_hash<UInt16> > >(
    const GTL::ghash_node<UInt16, UInt16, GTL::gidentity_hash<UInt16> > &, size_t);

// From src/ThirdParty_Scaleform/0x00961C40_FUN_00961C40.cpp
// FUNCTION: 0x00961C40 std::ghash_set<std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >,std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >::node_hashf,std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >::node_althashf,std::ghashset_entry<std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >,std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >::node_hashf> >::add<std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >::node_ref>
template void GTL::ghash_identity<UInt16, UInt16>::container::add<
    GTL::ghash_node<UInt16, UInt16, GTL::gidentity_hash<UInt16> >::node_ref>(
    const GTL::ghash_node<UInt16, UInt16, GTL::gidentity_hash<UInt16> >::node_ref &, size_t);

// From src/ThirdParty_Scaleform/0x00972C50_FUN_00972C50.cpp
// FUNCTION: 0x00972C50 std::ghash_set::remove_alt
template void GTL::ghash_set<GFxFontResource *, GFxFontHashOp>::remove_alt<GFxFontResource *>(GFxFontResource *const &);

// From src/ThirdParty_Scaleform/0x00972D00_FUN_00972D00.cpp
// FUNCTION: 0x00972D00 std::ghash_set::add
template void GTL::ghash_set<GFxFontResource *, GFxFontHashOp>::add<GFxFontResource *>(GFxFontResource *const &,
                                                                                       size_t);

// From src/ThirdParty_Scaleform/0x00973510_FUN_00973510.cpp
// FUNCTION: 0x00973510 std::ghash_set::set_raw_capacity
template void GTL::ghash_set<GFxFontResource *, GFxFontHashOp>::set_raw_capacity(size_t);

// From src/ThirdParty_Scaleform/0x0097E1A0_FUN_0097E1A0.cpp
// FUNCTION: 0x0097E1A0 std::ghash_set::set_raw_capacity
template void GASStringHash<SByte>::container::set_raw_capacity(size_t);

// FUNCTION: 0x00933D40 std::ghashset_entry<std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>,std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>::node_hashf>::ghashset_entry<std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>,std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>::node_hashf>
// FUNCTION: 0x00936610 std::ghash_set<std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>,std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>,std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>::node_hashf> >::check_expand
// FUNCTION: 0x0094F1F0 GFxMovieRoot::InvokeAliasInfo::operator=
// FUNCTION: 0x00951910 std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>::~ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>
// FUNCTION: 0x00952090 std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>
// FUNCTION: 0x009537F0 std::ghashset_entry<std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>,std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>::node_hashf>::ghashset_entry<std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>,std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>::node_hashf>
// FUNCTION: 0x00955BD0 std::ghash_set<std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>,std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>,std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>::node_hashf> >::clear
// FUNCTION: 0x009563F0 std::ghash_set<std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>,std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>,std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>::node_hashf> >::set_raw_capacity
// FUNCTION: 0x00957D40 std::ghash_set<std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>,std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>,std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor>::node_hashf> >::add<std::ghash_node<GASString,GFxMovieRoot::InvokeAliasInfo,GASStringHashFunctor> >
// FUNCTION: 0x00961F30 std::ghash_set<std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >,std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >::node_hashf,std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >::node_althashf,std::ghashset_entry<std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >,std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >::node_hashf> >::add<std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> > >
// FUNCTION: 0x0097E300 std::ghash_set<std::ghash_node<GASString,char,GASStringHashFunctor>,std::ghash_node<GASString,char,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,char,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,char,GASStringHashFunctor>,std::ghash_node<GASString,char,GASStringHashFunctor>::node_hashf> >::check_expand
