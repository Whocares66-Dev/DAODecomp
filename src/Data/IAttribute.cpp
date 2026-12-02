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

extern const int DAT_00AFFD3C;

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

// From src/Data/0x00406000_SmartData_IAttribute_GetMemberId.cpp
// FUNCTION: 0x00406000
unsigned int SmartData::IAttribute::GetMemberId(void *name)
{
    const WStr &s = *(const WStr *)name;
    unsigned int n = s.size;
    const wchar_t *p = s.c_str();
    return Crc32Wide((void *)p, n);
}

// From src/Data/0x00407230_SmartData_IAttribute_HasMember.cpp
// FUNCTION: 0x00407230
bool SmartData::IAttribute::HasMember(unsigned int id)
{
    const int found = HasKey(static_cast<NamedAttribute *>(this)->GetValueAddress(), id);
    bool result;
    // HasKey produces 0 or 1. The low byte is the VC8 bool result.
    memcpy(&result, &found, sizeof(result));
    return result;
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

// From src/Data/0x005C6280_SmartData_IAttribute_GetTypeTag.cpp
// FUNCTION: 0x005C6280
int *SmartData::IAttribute::GetTypeTag()
{
    return const_cast<int *>(&DAT_00AFFD3C);
}

// From src/Data/0x006CD820_SmartData_IAttribute_SetFromAttribute.cpp
// FUNCTION: 0x006CD820
bool SmartData::IAttribute::SetFromAttribute(void *other)
{
    SmartData::IAttribute *o = (SmartData::IAttribute *)other;
    void *a = o->GetTypeTag();
    void *b = this->GetTypeTag();
    if (b == a)
    {
        void **vt = *(void ***)this;
        void *p = ((Stub *)other)->GetAddress_0xC();
        ((void(__thiscall *)(void *, void *))vt[21])(this, p);
        return true;
    }
    return false;
}

// From src/Data/0x006EB1D0_SmartData_IAttribute_NotifyObservers.cpp
// FUNCTION: 0x006EB1D0
void SmartData::IAttribute::NotifyObservers()
{
    ((Stub::TailCallVirtual *)((char *)this + 4))->TailCallVirtual_0xC(this);
}

// From src/Data/0x0072A590_SmartData_IAttribute_RemoveMember.cpp
// FUNCTION: 0x0072A590
void SmartData::IAttribute::RemoveMember(unsigned int key)
{
    this->NotifyObservers();
}
