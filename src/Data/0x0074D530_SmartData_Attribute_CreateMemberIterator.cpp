#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)
namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    int pad0[3];
    T* value0C;
    void* CreateMemberIterator();
};
}

class ItemRepository {};

void* operator_new(unsigned int size);

// FUNCTION: 0x0074D530
template <>
void* SmartData::Attribute<ItemRepository*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    void* owner = value0C;
    if (owner != 0)
    {
        void* mem = operator_new(0xc);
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
