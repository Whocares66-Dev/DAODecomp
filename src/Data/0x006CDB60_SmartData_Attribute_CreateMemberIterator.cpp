#include "SmartData/PointerArrayMemberIteratorImpl.h"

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

void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

// FUNCTION: 0x006CDB60
template <>
void* SmartData::Attribute<ECBase::ECDynArray<HeroInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    void* p = operator_new(0xc);
    if (p != 0) {
        SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<HeroInfo*> >* iterator =
            (SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<HeroInfo*> >*)p;
        iterator->view = (ECBase::ECDynArray<HeroInfo*>*)((char*)this + 0xc);
        new (iterator) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<HeroInfo*> >;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}

