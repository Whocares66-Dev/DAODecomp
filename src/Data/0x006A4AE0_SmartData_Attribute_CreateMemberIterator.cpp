#include <new>
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)
class Equipment;



// FUNCTION: 0x006A4AE0
template <>
void* SmartData::Attribute<Equipment*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    Equipment* v = this->value;
    if (v != 0)
    {
        void* p = ::operator new(0xc);
        if (p != 0)
        {
            PointerArrayMemberIteratorImpl<Equipment>* it = (PointerArrayMemberIteratorImpl<Equipment>*)p;
            new (it) PointerArrayMemberIteratorImpl<Equipment>;
            it->view = v;
            it->index = 0;
            return it;
        }
    }
    return 0;
}
