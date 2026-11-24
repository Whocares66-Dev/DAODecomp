#include <new>
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)
class Backpack;


// FUNCTION: 0x0073FC10
template <>
void* SmartData::Attribute<Backpack*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    Backpack* c = this->value;
    if (c != 0)
    {
        void* p = ::operator new(0xc);
        if (p != 0)
        {
            PointerArrayMemberIteratorImpl<Backpack>* iterator = static_cast<PointerArrayMemberIteratorImpl<Backpack>*>(p);
            iterator->view = static_cast<Backpack*>(c);
            new (p) PointerArrayMemberIteratorImpl<Backpack>;
            iterator->index = 0;
            return iterator;
        }
    }
    return 0;
}
