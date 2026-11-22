#include "SmartData/PointerArrayMemberIteratorImpl.h"

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
    char pad0[0xc];
};
}

void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

// FUNCTION: 0x006EF1C0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ConversationRecord*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ConversationRecord*> > Impl;
    Impl* p = (Impl*)operator_new(0xc);
    if (p != 0) {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<ConversationRecord*>*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}
