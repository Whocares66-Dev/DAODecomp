#include <windows.h>
#include <new>
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)


namespace ECBase {
class PRCOffer;
}


// FUNCTION: 0x004ABCE0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ECBase::PRCOffer*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ECBase::PRCOffer*> > Impl;
    Impl* p = (Impl*)::operator new(0xc);
    if (p != 0) {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<ECBase::PRCOffer*>*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}
