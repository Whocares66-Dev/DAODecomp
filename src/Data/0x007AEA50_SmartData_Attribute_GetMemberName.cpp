#include "ECBase/ECDynArray.h"
#include "SmartData/ObserverNotification.h"
class PartyTacticEntry;

namespace SmartData {
template <class T>
class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* storage, unsigned int index);
};

class InternalStorage {};


template <class T, class L, class S, class N>
class Attribute {
public:
    int pad0[3];
    L lookup;
    void* GetMemberName(unsigned int index);
};
}

#include "Stub.h"

// FUNCTION: 0x007AEA50
template <>
void* SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry*>, SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PartyTacticEntry*> >, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int index)
{
    return lookup.GetMemberName(((Stub*)this)->GetAddress_0xC(), index);
}
