#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> BoolAttribute;
typedef SmartData::Attribute<ECBase::ECDynArray<BoolAttribute>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> BoolAttributeArray;

// FUNCTION: 0x00635560
template <>
BoolAttributeArray* BoolAttributeArray::Set(const ECBase::ECDynArray<BoolAttribute>& value)
{
    if (this->value != value)
    {
        this->value = value;
        void (BoolAttributeArray::*notify)(void*) = &Messages::Observable::NotifyObservers;
        (this->*notify)(this);
    }
    return this;
}