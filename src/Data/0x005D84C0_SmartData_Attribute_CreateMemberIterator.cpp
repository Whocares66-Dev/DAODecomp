#include "SmartData/PointerArrayMemberIteratorImpl.h"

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

inline void* operator new(unsigned int, void* where) { return where; }

// FUNCTION: 0x005D84C0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ModuleInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ModuleInfo*> > Impl;
    Impl* p = (Impl*)operator new(12);
    if (p != 0) {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<ModuleInfo*>*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}
