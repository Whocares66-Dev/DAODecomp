#include "Stub.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/ObserverNotification.h"

namespace ECBase {
class PartyMemberApproval;

}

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
    void* GetMemberName(unsigned int key);
};
}

// FUNCTION: 0x00632570
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ECBase::PartyMemberApproval*>, SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ECBase::PartyMemberApproval*>>, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return ((SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ECBase::PartyMemberApproval*>>*)((char*)this + 0xc))->GetMemberName(((Stub*)this)->GetAddress_0xC(), key);
}
