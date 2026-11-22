#include "SmartData/PointerArrayMemberIteratorImpl.h"

inline void* operator new(unsigned int, void* p) { return p; }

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

// FUNCTION: 0x00738D40
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::AppearanceSliderGroup*> > Impl;
    Impl* p = (Impl*)operator new(sizeof(Impl));
    if (p != 0) {
        p->view = (ECBase::ECDynArray<GUI::AppearanceSliderGroup*>*)((char*)this + 0xc);
        new (p) Impl;
        p->index = 0;
        return p;
    }
    return 0;
}

