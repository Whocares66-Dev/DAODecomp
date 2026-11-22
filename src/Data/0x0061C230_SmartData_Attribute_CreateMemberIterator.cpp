#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)
#include <new>

inline void* operator new(size_t size, ECBase::ECDynArray<GUIISOEntry*>* owner) throw()
{
    void* storage = ::operator new(size);
    if (storage)
        ((SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUIISOEntry*> >*)storage)->view = owner;
    return storage;
}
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

// FUNCTION: 0x0061C230
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUIISOEntry*> >* iterator =
        new ((ECBase::ECDynArray<GUIISOEntry*>*)((char*)this + 0xc))
            PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUIISOEntry*> >;
    if (iterator) {
        iterator->index = 0;
    }
    return iterator;
}
