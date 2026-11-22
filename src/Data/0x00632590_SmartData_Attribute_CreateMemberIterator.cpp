// Candidate for 0x00632590 SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator. Check: python tools/daocheck.py <this file>

#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)
void* __cdecl operator_new(unsigned int size);

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    int unk04[2];
    int value0C;
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x00632590
template <>
void* SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PartyMemberApproval*> > Iter;
    Iter* p = (Iter*)operator_new(0xc);
    if (p != 0) {
        p->view = (ECBase::ECDynArray<PartyMemberApproval*>*)((char*)this + 0xc);
        p->Iter::PointerArrayMemberIteratorImpl();
        p->index = 0;
        return p;
    }
    return 0;
}
