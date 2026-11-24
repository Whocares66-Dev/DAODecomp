#include <new>
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)




// FUNCTION: 0x007B52A0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef ECBase::ECDynArray<GUI::GUIPaperdoll::CharData*> Array;
    typedef SmartData::PointerArrayMemberIteratorImpl<Array> Iter;
    void* m = ::operator new(0xc);
    if (m != 0) {
        Iter* it = (Iter*)m;
        it->view = (Array*)((char*)this + 0xc);
        new (m) Iter;
        it->index = 0;
        return it;
    }
    return 0;
}

