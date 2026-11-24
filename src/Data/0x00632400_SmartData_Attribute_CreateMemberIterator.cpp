#include <new>
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)



// FUNCTION: 0x00632400
template <>
void* SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PartyPickerEntry*> > Iterator;
    Iterator* iterator = (Iterator*)::operator new(sizeof(Iterator));
    if (iterator) {
        iterator->view = (ECBase::ECDynArray<PartyPickerEntry*>*)((char*)this + 0xc);
        iterator->Iterator::PointerArrayMemberIteratorImpl();
        iterator->index = 0;
        return iterator;
    }
    return 0;
}


