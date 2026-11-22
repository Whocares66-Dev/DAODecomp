#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)
namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
};
}

void* __cdecl operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* where) { return where; }

// FUNCTION: 0x006EEE30
template <>
void* SmartData::Attribute<ECBase::ECDynArray<PlotGroup*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PlotGroup*> > Impl;
    Impl* p = (Impl*)operator_new(12);
    if (p != 0) {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<PlotGroup*>*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}
