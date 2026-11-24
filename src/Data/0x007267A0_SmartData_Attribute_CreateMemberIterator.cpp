#include <stddef.h>
#include <new>
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)



// FUNCTION: 0x007267A0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::Ingredient*> >* iterator = (SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::Ingredient*> >*)::operator new(sizeof(SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::Ingredient*> >));
    if (iterator) {
        iterator->view = (ECBase::ECDynArray<GUI::Ingredient*>*)((char*)this + 0xc);
        new (iterator) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::Ingredient*> >;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}
