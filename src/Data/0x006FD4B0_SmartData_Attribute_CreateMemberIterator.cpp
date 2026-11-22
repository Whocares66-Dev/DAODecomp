#include <new>
#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)
void* __cdecl operator_new(unsigned int size);

namespace ECBase {
class ArmyInfo {};
}

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    char pad0[0xc];
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x006FD4B0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ECBase::ArmyInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ECBase::ArmyInfo*> > Impl;
    Impl* p = (Impl*)operator_new(0xc);
    if (p != 0) {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<ECBase::ArmyInfo*>*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}
