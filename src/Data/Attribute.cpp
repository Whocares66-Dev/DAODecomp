#include "PCH/DataPCH.h"
#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "GUI/GUIScreenshotInfo.h"
#include "ECBase/ECHashMap.h"
#include "TlkString.h"
#include "SmartData/ObjectIDArrayMemberLookup.h"

typedef ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> > AttributeMembers;
typedef SmartData::Attribute<AttributeMembers, SmartData::NamedMemberLookup> AttributeTable;

template <>
ECBase::ECHashMap<unsigned int, ECBase::ECString> SmartData::NamedMemberLookup<AttributeMembers>::s_memberNames(
    (ECBase::ECString()));

int AttributeTable::GetMemberCount()
{
    return (int)value.size();
}

bool AttributeTable::vf20()
{
    return true;
}

ECBase::ECString *AttributeTable::GetTextInto(ECBase::ECString *out)
{
    return out;
}

double AttributeTable::GetNumber()
{
    return 0.0;
}

Messages::Observable *AttributeTable::GetObservable()
{
    return ObserverNotification::GetObservable();
}

AttributeMembers *AttributeTable::GetValueAddressForChange()
{
    return &value;
}

template <>
ECBase::ECDynArray<GUI::GUIScreenshotInfo *> *SmartData::Attribute<
    ECBase::ECDynArray<GUI::GUIScreenshotInfo *>, SmartData::IndexedPointerMemberLookup>::GetValueAddressForChange()
{
    return &this->value;
}

template <>
ECBase::ECDynArray<unsigned int> *SmartData::Attribute<ECBase::ECDynArray<unsigned int>,
                                                       ObjectIDArrayMemberLookup>::GetValueAddressForChange()
{
    return &this->value;
}

template <> TlkString *SmartData::Attribute<TlkString>::GetValueAddress()
{
    return &this->value;
}

// FUNCTION: 0x00735950 SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::CustomStorage,SmartData::ObserverNotification>::Attribute
template <>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage>::Attribute(const float &value) throw()
    : SmartData::CustomStorage<float>(value)
{
}
