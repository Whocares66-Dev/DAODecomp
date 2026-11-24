#include <new>
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)


// FUNCTION: 0x006AEE70
template <>
void* SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCreatureAttribute*> > Iterator;
    Iterator* p = (Iterator*)::operator new(sizeof(Iterator));
    if (p) {
        p->view = (ECBase::ECDynArray<CCreatureAttribute*>*)((char*)this + 0xc);
        new (p) Iterator;
        p->index = 0;
        return p;
    }
    return 0;
}
