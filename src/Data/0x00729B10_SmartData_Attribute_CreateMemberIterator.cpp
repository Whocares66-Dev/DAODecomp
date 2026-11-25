#include <new>
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)



// FUNCTION: 0x00729B10
template <>
void* SmartData::Attribute<FilteredGroupedItemView*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    FilteredGroupedItemView* v = value;
    if (v != 0)
    {
        void* p = ::operator new(12);
        if (p != 0)
        {
            PointerArrayMemberIteratorImpl<FilteredGroupedItemView>* iterator = (PointerArrayMemberIteratorImpl<FilteredGroupedItemView>*)p;
            iterator->view = v;
            new (p) PointerArrayMemberIteratorImpl<FilteredGroupedItemView>;
            iterator->index = 0;
            return iterator;
        }
    }
    return 0;
}


