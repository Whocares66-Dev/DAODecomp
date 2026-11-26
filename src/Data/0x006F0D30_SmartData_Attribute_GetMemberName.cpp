#include "Stub.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/NoMemberLookup.h"

namespace ECBase {
class ECDynArray {};
}

namespace SmartData {

class IndexedMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};
class InternalStorage {};


template <class T, class L, class S, class N>
class Attribute {
public:
    int pad0[3];
    IndexedMemberLookup lookup;
    void* GetMemberName(unsigned int key);
};
}

// FUNCTION: 0x006F0D30
template <>
void* SmartData::Attribute<ECBase::ECDynArray, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return lookup.GetMemberName(((Stub*)this)->GetAddress_0xC(), key);
}
