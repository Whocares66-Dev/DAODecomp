#include "SmartData/Attribute.h"

#include "TlkString.h"

#include <LocString.h>

#include "Stub.h"

// FUNCTION: 0x006F0C40
bool operator==(const SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>& a, void* b)
{
    return ((LocString*)((Stub*)(void*)&a)->GetAddress_0xC())->operator==(*(const LocString*)((Stub*)b)->GetAddress_0xC());
}
