#include <new>
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"



// FUNCTION: 0x0062B790
template <>
void* SmartData::Attribute<ECBase::ECDynArray<AbilityInstance*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<AbilityInstance*> >* p =
        (SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<AbilityInstance*> >*)::operator new(0xc);
    if (p != 0) {
        p->view = (ECBase::ECDynArray<AbilityInstance*>*)((char*)this + 0xc);
        new (p) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<AbilityInstance*> >;
        p->index = 0;
        return p;
    }
    return 0;
}
