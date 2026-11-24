#include <new>
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)

#include <new>



// FUNCTION: 0x004AB9C0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PRCInstalledContent*> > Impl;
    Impl* p = (Impl*)::operator new(sizeof(Impl));
    if (p != 0) {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<PRCInstalledContent*>*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}
