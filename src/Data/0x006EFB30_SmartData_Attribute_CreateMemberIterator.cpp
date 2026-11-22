#include "SmartData/PointerArrayMemberIteratorImpl.h"
void* __cdecl operator_new(unsigned int size);
inline void* __cdecl operator new(unsigned int, void* p) { return p; }

namespace ECBase {
class ConversationLine;
}

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    int unk00[3];
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x006EFB30
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ECBase::ConversationLine*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ECBase::ConversationLine*> > Impl;
    Impl* p = (Impl*)operator_new(12);
    if (p != 0) {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<ECBase::ConversationLine*>*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}
