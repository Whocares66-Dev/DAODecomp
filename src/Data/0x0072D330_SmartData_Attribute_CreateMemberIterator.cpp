#include <intrin.h>
#include <new>
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)



// FUNCTION: 0x0072D330
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef ECBase::ECDynArray<GUI::GeneralScoreboardEntry*> Array;
    typedef PointerArrayMemberIteratorImpl<Array> Iter;
    Iter* it = (Iter*)::operator new(0xc);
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


