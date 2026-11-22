#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
};
}

void* operator_new(unsigned int size);

__forceinline void* operator new(unsigned int, void* p) { return p; }

// FUNCTION: 0x007B52A0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef ECBase::ECDynArray<GUI::GUIPaperdoll::CharData*> Array;
    typedef SmartData::PointerArrayMemberIteratorImpl<Array> Iter;
    void* m = operator_new(0xc);
    if (m != 0) {
        Iter* it = (Iter*)m;
        it->view = (Array*)((char*)this + 0xc);
        new (m) Iter;
        it->index = 0;
        return it;
    }
    return 0;
}

