#include <new>
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)


// FUNCTION: 0x006EEE30
template <>
void* SmartData::Attribute<ECBase::ECDynArray<PlotGroup*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PlotGroup*> > Impl;
    Impl* p = (Impl*)::operator new(12);
    if (p != 0) {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<PlotGroup*>*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}
