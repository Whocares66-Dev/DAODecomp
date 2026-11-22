#include <new>
#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)
void* __cdecl operator_new(unsigned int size);

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    int unk00[3];
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x006EECA0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<JournalEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<JournalEntry*> > Impl;
    Impl* p = (Impl*)operator_new(0xc);
    if (p != 0) {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<JournalEntry*>*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}
