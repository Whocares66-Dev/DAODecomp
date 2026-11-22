#include <new>
#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)
namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
    int pad0[3];
};
}

inline void* operator new(size_t size, ECBase::ECDynArray<CCObject*>* view)
{
    void* storage = ::operator new(size);
    if (storage)
        static_cast<SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCObject*> >*>(storage)->view = view;
    return storage;
}

// FUNCTION: 0x006EFCC0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<CCObject*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCObject*> >* p = new ((ECBase::ECDynArray<CCObject*>*)((char*)this + 0xc)) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCObject*> >;
    if (p)
        p->index = 0;
    return p;
}