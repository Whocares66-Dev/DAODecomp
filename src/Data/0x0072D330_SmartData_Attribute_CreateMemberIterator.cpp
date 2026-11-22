#include <intrin.h>
#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)

void* operator_new(unsigned int size);

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    int pad0[3];
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x0072D330
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef ECBase::ECDynArray<GUI::GeneralScoreboardEntry*> Array;
    typedef PointerArrayMemberIteratorImpl<Array> Iter;
    Iter* it = (Iter*)operator_new(0xc);
    if (it != 0)
    {
        it->view = (Array*)((char*)this + 0xc);
        _ReadWriteBarrier();
        it->PointerArrayMemberIteratorImpl<Array>::PointerArrayMemberIteratorImpl();
        it->index = 0;
        return it;
    }
    return 0;
}


