#include "SmartData/PointerArrayMemberIteratorImpl.h"

inline void* operator new(unsigned int, void* p) { return p; }

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    int pad0[3];
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x00693840
template <>
void* SmartData::Attribute<ECBase::ECDynArray<Tutorial*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Tutorial*> > Iterator;
    Iterator* p = (Iterator*)operator new(sizeof(Iterator));
    if (p != 0) {
        p->view = (ECBase::ECDynArray<Tutorial*>*)((char*)this + 0xc);
        new (p) Iterator;
        p->index = 0;
        return p;
    }
    return 0;
}
