#include <new>
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"

namespace ECBase {
class ConversationLine;
}


// FUNCTION: 0x006EFB30
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ECBase::ConversationLine*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ECBase::ConversationLine*> > Impl;
    Impl* p = (Impl*)::operator new(12);
    if (p != 0) {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<ECBase::ConversationLine*>*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}
