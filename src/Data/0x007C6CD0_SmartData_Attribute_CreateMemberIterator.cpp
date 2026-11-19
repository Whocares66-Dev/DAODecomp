namespace ECBase {
class MapLocation {};
template <class T>
class ECDynArray {};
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
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x007C6CD0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ECBase::MapLocation*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ECBase::MapLocation*> > Impl;
    Impl* p = new Impl((char*)this + 0xc);
    return p;
}
