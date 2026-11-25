#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

typedef SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> ShortAttribute;
typedef SmartData::Attribute<ECBase::ECDynArray<ShortAttribute>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> ShortAttributeArray;

// FUNCTION: 0x006B3F80
template <>
ShortAttributeArray* ShortAttributeArray::Set(const ECBase::ECDynArray<ShortAttribute>& value)
{
    if (this->value != value)
    {
        this->value = value;
        void (ShortAttributeArray::*notify)(void*) = &Messages::Observable::NotifyObservers;
        (this->*notify)(this);
    }
    return this;
}