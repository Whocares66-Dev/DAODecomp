#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
struct Stub {
    void* GetAddress_0xC();
};

namespace ECBase {

template <class T>
class ECDynArray {};
}

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
class IndexedMemberLookup {
public:
    void* GetMemberName(void* array, int index);
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* GetMemberName(int index);
};
}

// FUNCTION: 0x005DFEC0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(int index)
{
    return ((SmartData::IndexedMemberLookup*)((char*)this + 0xc))->GetMemberName(((Stub*)this)->GetAddress_0xC(), index);
}
