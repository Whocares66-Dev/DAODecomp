#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)
#include <new>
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

void* __cdecl operator_new(unsigned int size);

// FUNCTION: 0x006EFE50
template <>
void* SmartData::Attribute<ECBase::ECDynArray<PlotTip*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PlotTip*> > Impl;
    Impl* p = (Impl*)operator_new(12);
    if (p != 0) {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<PlotTip*>*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}
