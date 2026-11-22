#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)
void* __cdecl operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* where) { return where; }

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    int pad0[3];
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x006AEE70
template <>
void* SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCreatureAttribute*> > Iterator;
    Iterator* p = (Iterator*)operator_new(sizeof(Iterator));
    if (p) {
        p->view = (ECBase::ECDynArray<CCreatureAttribute*>*)((char*)this + 0xc);
        new (p) Iterator;
        p->index = 0;
        return p;
    }
    return 0;
}
