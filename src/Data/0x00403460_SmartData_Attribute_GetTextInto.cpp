#include "ECBase/ECString.h"

#include "Stub.h"

#include "SmartData/Attribute.h"

// FUNCTION: 0x00403460
template <>
void* SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetTextInto(void* out)
{
    ECBase::ECString* p = (ECBase::ECString*)this->GetValueAddress();
    ECBase::ECString& (ECBase::ECString::*copy)(const ECBase::ECString&) = &ECBase::ECString::operator=;
    (((ECBase::ECString*)out)->*copy)(*p);
    return out;
}
