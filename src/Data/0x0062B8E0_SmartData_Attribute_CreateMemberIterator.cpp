#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)
#include <new>

void* __cdecl operator_new(unsigned int size);

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
    char pad0[0x0c];
};
}

// FUNCTION: 0x0062B8E0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<AbilityGUIInfo*> > Impl;
    Impl* p = (Impl*)operator_new(12);
    if (p != 0) {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<AbilityGUIInfo*>*)((char*)this + 0x0c);
        p->index = 0;
        return p;
    }
    return 0;
}
