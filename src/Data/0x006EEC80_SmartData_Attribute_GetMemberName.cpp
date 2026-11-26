#include "Stub.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/NoMemberLookup.h"

namespace SmartData {
class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};


class InternalStorage {};


template <class T, class L, class S, class N>
class Attribute {
public:
    void* GetMemberName(unsigned int key);
};
}

namespace ECBase {
class ECDynArray {};
}

class JournalEntry;

// FUNCTION: 0x006EEC80
template <>
void* SmartData::Attribute<ECBase::ECDynArray, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return ((SmartData::IndexedPointerMemberLookup*)((char*)this + 0xc))->GetMemberName(((Stub*)this)->GetAddress_0xC(), key);
}
