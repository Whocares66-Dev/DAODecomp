#include "SmartData/ObserverNotification.h"
#include "SmartData/Attribute.h"
#include "Stub.h"

namespace SmartData {

void ConvertBoolFromString(void* string, unsigned char* out);

}

// FUNCTION: 0x0073B200
template <>
void SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    int v;
    *(unsigned char*)&v = ((Stub*)this)->GetByte_0xC();
    SmartData::ConvertBoolFromString(text, (unsigned char*)&v);
    this->Set(v);
}
