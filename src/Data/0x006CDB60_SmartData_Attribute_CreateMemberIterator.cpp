#include <new>
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"



// FUNCTION: 0x006CDB60
template <>
void* SmartData::Attribute<ECBase::ECDynArray<HeroInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    void* p = ::operator new(0xc);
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

