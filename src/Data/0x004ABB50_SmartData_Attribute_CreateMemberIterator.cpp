// Candidate for 0x004ABB50 SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator. Check: python tools/daocheck.py <this file>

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
    void* CreateMemberIterator();
    char pad0[0xc];
};
}

// FUNCTION: 0x004ABB50
template <>
void* SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PRCDownloadingContent*> > Impl;
    Impl* p = (Impl*)operator_new(0xc);
    if (p != 0) {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<PRCDownloadingContent*>*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}
