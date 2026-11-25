#include "SmartData/NamedMemberLookup.h"
#include "SmartData/IAttribute.h"

extern ECBase::ECString g_emptyString;

// FUNCTION: 0x00407350
template <>
void* SmartData::NamedMemberLookup<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> > >::GetMemberName(
    ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >* members, unsigned int id)
{
    if (s_memberNames.size() != 0 && s_memberNames.find(id) != s_memberNames.end()) {
        return s_memberNames.Find(id);
    }
    return &g_emptyString;
}
