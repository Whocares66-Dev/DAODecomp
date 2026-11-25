#include "SmartData/Attribute.h"

// FUNCTION: 0x005DDBC0
template <>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Set(float value)
{
    if (this->value != value) {
        this->value = value;
        // through the vcall thunk 0x00868040 (Observable's slot 3)
        void (Messages::Observable::*notify)(void*) = &Messages::Observable::NotifyObservers;
        (static_cast<ObserverNotification*>(this)->*notify)(this);
    }
    return this;
}
