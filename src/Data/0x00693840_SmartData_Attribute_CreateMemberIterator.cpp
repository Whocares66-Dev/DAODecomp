#include <new>
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"



// FUNCTION: 0x00693840
template <>
void* SmartData::Attribute<ECBase::ECDynArray<Tutorial*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Tutorial*> > Iterator;
    Iterator* p = (Iterator*)operator new(sizeof(Iterator));
    if (p != 0) {
        p->view = (ECBase::ECDynArray<Tutorial*>*)((char*)this + 0xc);
        new (p) Iterator;
        p->index = 0;
        return p;
    }
    return 0;
}
