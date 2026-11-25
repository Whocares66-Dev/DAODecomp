#include "AbilityInstance.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

typedef SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AbilityInstanceAttribute;

// out of line in the exe (the array's operator!=): declared, not instantiated here
template<> bool ECBase::ECDynArray<AbilityInstanceAttribute>::operator!=(const ECDynArray& other);

// FUNCTION: 0x0062D310
template <>
SmartData::Attribute<ECBase::ECDynArray<AbilityInstanceAttribute>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*
SmartData::Attribute<ECBase::ECDynArray<AbilityInstanceAttribute>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Set(const ECBase::ECDynArray<AbilityInstanceAttribute>& newArray)
{
    if (this->value != newArray) {
        this->value = newArray;
        void (Attribute::*notify)(void*) = &Messages::Observable::NotifyObservers;
        (this->*notify)(this);
    }
    return this;
}
