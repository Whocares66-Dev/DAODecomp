#include <LocString.h>

#include "Stub.h"


class TlkString {};

#include "SmartData/Attribute.h"

// FUNCTION: 0x005DDE30
template <>
void* SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetTextInto(void* out)
{
    LocString* loc = (LocString*)this->GetValueAddress();
    void* text = loc->GetText();
    ((ECBase::ECString*)out)->operator=(*(ECBase::ECString*)text);
    return out;
}
