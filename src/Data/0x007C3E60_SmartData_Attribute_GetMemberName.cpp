#include "Stub.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/ObserverNotification.h"

class CCWayPoint {};

namespace SmartData {
template <class T>
class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int key);
};
class InternalStorage {};


template <class T, class L, class S, class N>
class Attribute {
public:
    int pad0[3];
    L lookup;
    void* GetMemberName(unsigned int key);
};
}

// FUNCTION: 0x007C3E60
template <>
void* SmartData::Attribute<ECBase::ECDynArray<CCWayPoint*>, SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCWayPoint*>>, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return lookup.GetMemberName(((Stub*)this)->GetAddress_0xC(), key);
}
