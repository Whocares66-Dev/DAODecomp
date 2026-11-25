#include "SmartData/NamedMemberLookup.h"
#include "SmartData/NullAttribute.h"

namespace SmartData {
extern NullAttribute g_nullAttribute;
}

// FUNCTION: 0x004072F0
template <>
void* __cdecl SmartData::NamedMemberLookup<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> > >::FindMember(
    ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >* members, unsigned int id)
{
    if (members->size() != 0 && members->find(id) != members->end()) {
        return *members->Find(id);
    }
    return &g_nullAttribute;
}
