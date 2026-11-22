#include <new>
#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)
class Equipment;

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
    T value0C;
    void* CreateMemberIterator();
};
}

void* operator_new(unsigned int size);

// FUNCTION: 0x006A4AE0
template <>
void* SmartData::Attribute<Equipment*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    Equipment* v = this->value0C;
    if (v != 0)
    {
        void* p = operator_new(0xc);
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
