#include "ECBase/ECString.h"
#include <string.h>
#include "SmartData/Attribute.h"

extern ECBase::ECString g_emptyString;

unsigned int __cdecl Crc32Wide(const void *data, int length);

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
class NullAttribute;
extern NullAttribute g_nullAttribute;
} // namespace SmartData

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

// folded in the exe with 0x005C6280 (SmartData::Attribute<...>::IAttribute::GetTypeTag)
int *SmartData::IAttribute::GetTypeTag()
{
    extern const int DAT_00AFFD3C;
    return const_cast<int *>(&DAT_00AFFD3C);
}

// The float attribute's type tag (the address library files this under another attribute type): the
// address of an .rdata constant. GUIDebugOptions::OnShow calls it.
// FUNCTION: 0x0072A510
template <> int *SmartData::Attribute<float>::GetTypeTag()
{
    extern const int DAT_00B190A4;
    return const_cast<int *>(&DAT_00B190A4);
}

// From src/Data/0x0072A590_SmartData_IAttribute_RemoveMember.cpp
// FUNCTION: 0x0072A590
void SmartData::IAttribute::RemoveMember(unsigned int key)
{
    this->NotifyObservers();
}
