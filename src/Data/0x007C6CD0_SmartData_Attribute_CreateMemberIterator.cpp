#include <new>
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)

namespace ECBase {
class MapLocation {};
}



// FUNCTION: 0x007C6CD0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ECBase::MapLocation*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ECBase::MapLocation*> > Impl;
    Impl* p = (Impl*)::operator new(sizeof(Impl));
    if (p != 0) {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<ECBase::MapLocation*>*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}
