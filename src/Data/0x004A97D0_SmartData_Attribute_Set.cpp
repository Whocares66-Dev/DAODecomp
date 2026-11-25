#include "SmartData/Attribute.h"

// FUNCTION: 0x004A97D0
template <>
SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*
SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Set(int value)
{
    if (this->value != value) {
        this->value = value;
        // the observers through Observable's slot 3 (NotifyObservers), called by member pointer: the vcall thunk 0x00868040
        void (Attribute::*notify)(void*) = &Messages::Observable::NotifyObservers;
        (this->*notify)(this);
    }
    return this;
}
