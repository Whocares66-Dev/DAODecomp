#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
void* operator_new(unsigned int size);

namespace ECBase {

template <class T> class ECDynArray {};
}

namespace SmartData {
class NoMemberLookup {};
class IndexedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T>
class ArrayMemberIteratorImpl {
public:
    ArrayMemberIteratorImpl(void* c) {
        container = c;
        unk08 = 0;
    }
    virtual ~ArrayMemberIteratorImpl() {}
    void* container;
    int unk08;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    char pad0[0xc];
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x005E0010
template <>
void* SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::ArrayMemberIteratorImpl<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>>> Impl;
    Impl* p = (Impl*)operator_new(0xc);
    if (p != 0) {
        p->Impl::ArrayMemberIteratorImpl((char*)this + 0xc);
        return p;
    }
    return 0;
}
