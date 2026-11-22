#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
struct Stub {
    void* GetAddress_0xC();
};

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
};

typedef Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> ECStringAttribute;
bool operator==(const ECStringAttribute& a, const ECStringAttribute& b);
}

// FUNCTION: 0x004A98A0
bool SmartData::operator==(const ECStringAttribute& a, const ECStringAttribute& b)
{
    return ((ECBase::ECString*)((Stub*)&a)->GetAddress_0xC())->operator==(*(const ECBase::ECString*)((Stub*)&b)->GetAddress_0xC());
}
