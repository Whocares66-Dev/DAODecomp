#include "SmartData/Attribute.h"

// FUNCTION: 0x00403380
template <>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Set(const ECBase::ECString& text)
{
    if (this->value != const_cast<ECBase::ECString*>(&text)) {
        this->value = text;
        // the observers through Observable's slot 3 (NotifyObservers), called by member pointer: the vcall thunk 0x00868040
        void (Attribute::*notify)(void*) = &Messages::Observable::NotifyObservers;
        (this->*notify)(this);
    }
    return this;
}
