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

// From src/ThirdParty_Scaleform/0x00919500_FUN_00919500.cpp
// FUNCTION: 0x00919500 std::ghash_set::set_raw_capacity
template void GFxStringHash<UInt>::container::set_raw_capacity(size_t);

class GASEnvironmentAccess : public GASEnvironment
{
  public:
    typedef RecursionGuardHash Hash;
    typedef RecursionDescr Descr;
};

// GASEnvironment::RecursionGuardHash (ghash_uncached<const void*,
// RecursionDescr, gidentity_hash<const void*>>): inserts an entry with its
// hash.
// FUNCTION: 0x00936910 std::ghash_set<std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >,std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >::node_hashf,std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >::node_althashf,std::ghashset_entry<std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >,std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >::node_hashf> >::add<std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> > >
template void GASEnvironmentAccess::Hash::container::add<
    GTL::ghash_node<const void *, GASEnvironmentAccess::Descr, GTL::gidentity_hash<const void *> > >(
    const GTL::ghash_node<const void *, GASEnvironmentAccess::Descr, GTL::gidentity_hash<const void *> > &, size_t);

// GASStringHash<GASValue> (GASLocalFrame::Variables's type): inserts a key and
// value with their hash.
// FUNCTION: 0x009388A0 std::ghash_set::add
template void GASStringHash<GASValue>::container::add<
    GTL::ghash_node<GASString, GASValue, GASStringHashFunctor>::node_ref>(
    const GTL::ghash_node<GASString, GASValue, GASStringHashFunctor>::node_ref &, size_t);

// From src/ThirdParty_Scaleform/0x00961140_FUN_00961140.cpp
// FUNCTION: 0x00961140 std::ghash_set::begin
template HashSet8::const_iterator HashSet8::base_class::begin() const;
