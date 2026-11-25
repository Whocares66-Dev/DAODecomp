#include "ECBase/ECString.h"
#include "SmartData/ExternalStorage.h"
#include "SmartData/Attribute.h"

typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage, SmartData::ObserverNotification> ExternalStringAttribute;

// FUNCTION: 0x00696730
template <>
ExternalStringAttribute* ExternalStringAttribute::Set(const ECBase::ECString& value)
{
    if (this->value->operator!=((ECBase::ECString*)&value))
    {
        *this->value = value;
        void (ExternalStringAttribute::*notify)(void*) = &Messages::Observable::NotifyObservers;
        (this->*notify)(this);
    }
    return this;
}