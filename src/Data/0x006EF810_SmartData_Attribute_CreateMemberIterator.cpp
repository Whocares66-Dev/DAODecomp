#include <new>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
void* __cdecl operator_new(unsigned int size);

namespace ECBase {

template <class T> class ECDynArray {};
}
class ChanterEntry;

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T>
class PointerArrayMemberIteratorImpl {
public:
    virtual ~PointerArrayMemberIteratorImpl();
    void* owner;
    void* unk08;
    PointerArrayMemberIteratorImpl(void* o) : owner(o), unk08(0) {}
};

template <class T, class L, class S, class N>
class Attribute {
public:
    char pad0[0xc];
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x006EF810
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ChanterEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ChanterEntry*> > Impl;
    Impl* p = (Impl*)operator_new(0xc);
    if (p != 0) {
        return new (p) Impl((char*)this + 0xc);
    }
    return 0;
}
