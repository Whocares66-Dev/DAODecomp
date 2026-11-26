#include "Stub.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/ObserverNotification.h"

class MapLocation;

namespace SmartData {
class InternalStorage {};


template <class T>
class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* GetMemberName(unsigned int index);
    char pad0[0xc];
};
}

// FUNCTION: 0x007C6CB0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<MapLocation*>, SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<MapLocation*>>, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int index)
{
    SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<MapLocation*>>* lk =
        (SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<MapLocation*>>*)((char*)this + 0xc);
    return lk->GetMemberName(((Stub*)this)->GetAddress_0xC(), index);
}
