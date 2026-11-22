#include "SmartData/PointerArrayMemberIteratorImpl.h"
#include <new>

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    int unk00;
    int unk04;
    int unk08;
    Inventory* value0C;
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x006A4B90
template <>
void* SmartData::Attribute<Inventory*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    Inventory* owner = value0C;
    if (owner != 0)
    {
        SmartData::PointerArrayMemberIteratorImpl<Inventory>* result = static_cast<SmartData::PointerArrayMemberIteratorImpl<Inventory>*>(::operator new(sizeof(SmartData::PointerArrayMemberIteratorImpl<Inventory>)));
        if (result != 0)
        {
            result->view = owner;
            new (result) SmartData::PointerArrayMemberIteratorImpl<Inventory>;
            result->index = 0;
            return result;
        }
        return 0;
    }
    return 0;
}
