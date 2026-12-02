#include "ECBase/ECString.h"
#include <string.h>
#include "SmartData/Attribute.h"

extern ECBase::ECString g_emptyString;

unsigned int __cdecl Crc32Wide(void *data, int length);

struct WStr
{
    int unk0;
    wchar_t *ptr;
    int pad8[3];
    unsigned int size;
    unsigned int res;
    const wchar_t *c_str() const
    {
        return res >= 8 ? ptr : (const wchar_t *)&ptr;
    }
};

typedef ECBase::ECHashMap<unsigned int, SmartData::IAttribute *> AttrMap;
typedef SmartData::Attribute<AttrMap, SmartData::NamedMemberLookup> NamedAttribute;

static inline int HasKey(AttrMap *h, unsigned int key)
{
    if (!h->empty())
    {
        AttrMap::iterator endIt = h->end();
        AttrMap::iterator it = h->lower_bound(key);
        if (it != endIt)
        {
            return 1;
        }
    }
    return 0;
}

namespace SmartData
{
extern int g_nullAttribute;
}

extern int DAT_00affd3c;

// From src/Data/0x00401D80_SmartData_IAttribute_IAttribute.cpp
// FUNCTION: 0x00401D80
SmartData::IAttribute::~IAttribute()
{
}

// From src/Data/0x00403500_SmartData_IAttribute_GetMemberName.cpp
// FUNCTION: 0x00403500
void *SmartData::IAttribute::GetMemberName(unsigned int key)
{
    return &g_emptyString;
}



// From src/Data/0x004AA9F0_SmartData_IAttribute_FindMember.cpp
// FUNCTION: 0x004AA9F0
void *SmartData::IAttribute::FindMember(unsigned int token)
{
    return &SmartData::g_nullAttribute;
}

// From src/Data/0x004AB890_SmartData_IAttribute_AddMember.cpp
// FUNCTION: 0x004AB890
void SmartData::IAttribute::AddMember(unsigned int key, void *value)
{
    this->NotifyObservers();
}




// From src/Data/0x0072A590_SmartData_IAttribute_RemoveMember.cpp
// FUNCTION: 0x0072A590
void SmartData::IAttribute::RemoveMember(unsigned int key)
{
    this->NotifyObservers();
}
