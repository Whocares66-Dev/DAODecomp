#include "ECBase/ECString.h"

#include "Stub.h"

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* GetTextInto(void* out);
};
}

// FUNCTION: 0x00403460
template <>
void* SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetTextInto(void* out)
{
    ECBase::ECString* p = (ECBase::ECString*)((Stub*)this)->GetAddress_0xC();
    ECBase::ECString& (ECBase::ECString::*copy)(const ECBase::ECString&) = &ECBase::ECString::operator=;
    (((ECBase::ECString*)out)->*copy)(*p);
    return out;
}
