// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"

class GASEnvironmentAccess : public GASEnvironment
{
public:
    typedef RecursionGuardHash Hash;
    typedef RecursionDescr Descr;
};

template<> void GASEnvironmentAccess::Hash::container::set_raw_capacity(size_t);

// GASEnvironment::RecursionGuardHash (ghash_uncached<const void*, RecursionDescr, gidentity_hash<const void*>>): inserts an entry with its hash.
// FUNCTION: 0x00936910 std::ghash_set::add
template void GASEnvironmentAccess::Hash::container::add<
    GTL::ghash_node<const void*, GASEnvironmentAccess::Descr, GTL::gidentity_hash<const void*> >
>(const GTL::ghash_node<const void*, GASEnvironmentAccess::Descr, GTL::gidentity_hash<const void*> >&, size_t);
