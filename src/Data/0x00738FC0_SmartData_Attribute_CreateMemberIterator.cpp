// Candidate for 0x00738FC0 SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float>*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator. Check: python tools/daocheck.py <this file>

#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)
void* __cdecl operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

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

// FUNCTION: 0x00738FC0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float>*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::AppearanceSlider<float>*> > Impl;
    Impl* p = (Impl*)operator_new(12);
    if (p != 0) {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<GUI::AppearanceSlider<float>*>*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}
