#include <new>
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"
#include <new>


// FUNCTION: 0x006A4B90
template <>
void* SmartData::Attribute<Inventory*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    Inventory* owner = value;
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
