#include <new>
#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
};
}

void* operator_new(unsigned int size);

// FUNCTION: 0x006EEFC0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<CodexGroup*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CodexGroup*> > Impl;
    Impl* p = (Impl*)operator_new(sizeof(Impl));
    if (p != 0) {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<CodexGroup*>*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

