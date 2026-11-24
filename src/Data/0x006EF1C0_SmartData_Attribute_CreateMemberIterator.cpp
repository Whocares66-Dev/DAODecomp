#include <new>
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"



// FUNCTION: 0x006EF1C0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ConversationRecord*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ConversationRecord*> > Impl;
    Impl* p = (Impl*)::operator new(0xc);
    if (p != 0) {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<ConversationRecord*>*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}
