void* __cdecl operator_new(unsigned int size);

namespace ECBase {
class ArmyInfo {};
template <class T> class ECDynArray {};
}

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T>
class PointerArrayMemberIteratorImpl {
public:
    PointerArrayMemberIteratorImpl(void* owner) : owner_(owner), index_(0) {}
    virtual ~PointerArrayMemberIteratorImpl() {}
    void* owner_;
    int index_;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    char pad0[0xc];
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x006FD4B0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ECBase::ArmyInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ECBase::ArmyInfo*> > Impl;
    Impl* p = (Impl*)operator_new(0xc);
    if (p != 0) {
        p->Impl::PointerArrayMemberIteratorImpl((char*)this + 0xc);
        return p;
    }
    return 0;
}
