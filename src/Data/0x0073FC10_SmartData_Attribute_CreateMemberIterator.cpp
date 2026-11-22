#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)
void* operator_new(unsigned int size);
class Backpack;
__forceinline void* operator new(unsigned int, void* p) { return p; }

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    char pad0[0xc];
    void* container0C;
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x0073FC10
template <>
void* SmartData::Attribute<Backpack*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    void* c = this->container0C;
    if (c != 0)
    {
        void* p = operator_new(0xc);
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
