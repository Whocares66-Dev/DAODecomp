#include <new>
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)

class ItemRepository {};


// FUNCTION: 0x0074D530
template <>
void* SmartData::Attribute<ItemRepository*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    void* owner = value;
    if (owner != 0)
    {
        void* mem = ::operator new(0xc);
        if (mem != 0)
        {
            ((PointerArrayMemberIteratorImpl<ItemRepository>*)mem)->PointerArrayMemberIteratorImpl<ItemRepository>::PointerArrayMemberIteratorImpl();
            ((PointerArrayMemberIteratorImpl<ItemRepository>*)mem)->view = (ItemRepository*)owner;
            ((PointerArrayMemberIteratorImpl<ItemRepository>*)mem)->index = 0;
            return mem;
        }
    }
    return 0;
}
