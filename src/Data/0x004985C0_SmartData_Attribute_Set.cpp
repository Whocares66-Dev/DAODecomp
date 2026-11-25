#include "SmartData/Attribute.h"

// FUNCTION: 0x004985C0
template <>
SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*
SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Set(short value)
{
    if (this->value != value) {
        this->value = value;
        // the observers through Observable's slot 3 (NotifyObservers), called by member pointer: the vcall thunk 0x00868040
        void (Attribute::*notify)(void*) = &Messages::Observable::NotifyObservers;
        (this->*notify)(this);
    }
    return this;
}
