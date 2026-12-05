#include "PCH/DataPCH.h"
#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"
#include "TlkString.h"
#include "HashMapUIntToString.h"

template <>
inline __declspec(noinline) void *SmartData::Attribute<TlkString, SmartData::NoMemberLookup>::GetTextInto(void *out)
{
    LocString *loc = static_cast<LocString *>(this->GetValueAddress());
    void *text = loc->GetText();
    static_cast<ECBase::ECString *>(out)->operator=(*static_cast<ECBase::ECString *>(text));
    return out;
}

namespace SmartData
{
class NullAttribute;

extern NullAttribute g_nullAttribute;

} // namespace SmartData
template <>
void *SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString> >,
                           SmartData::IndexedMemberLookup>::FindMember(unsigned int id);

// From src/Data/0x004133A0_SmartData_Attribute_SetMemberName.cpp
// FUNCTION: 0x004133A0
void SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute *>, SmartData::NamedMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::SetMemberName(void *name,
                                                                                                      unsigned int key)
{
    unsigned int k = key;
    static_cast<HashMapUIntToString &>(NamedMemberLookup::s_memberNames)
        .TryInsert(&k, *static_cast<ECBase::ECString *>(name));
}

// FUNCTION: 0x006F0DC0
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString> >,
                                                       SmartData::IndexedMemberLookup>::FindMember(unsigned int id)
{
    T *array = GetValueAddress();
    size_t index = id;
    if (array->size() > index)
    {
        return static_cast<void *>(&(*array)[index]);
    }
    return &g_nullAttribute;
}

void EmitAttrTlkArrayFindMember(
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString> >, SmartData::IndexedMemberLookup> *a,
    unsigned int id)
{
    a->SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString> >,
                            SmartData::IndexedMemberLookup>::FindMember(id);
}

template <>
ECBase::ECHashMap<unsigned int, ECBase::ECString>::ECHashMap(ECBase::ECString value)
    : defaultKey(0), defaultValue(value)
{
}

template <>
ECBase::ECHashMap<unsigned int, ECBase::ECString> SmartData::NamedMemberLookup<ECBase::ECHashMap<
    unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> > >::s_memberNames((ECBase::ECString()));
