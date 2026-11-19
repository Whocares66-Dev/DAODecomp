namespace ECBase {
template <class T> class ECDynArray {};
}

namespace SmartData {
class NoMemberLookup {};
class IndexedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
};

template <class T>
class ArrayMemberIteratorImpl {
public:
    ArrayMemberIteratorImpl(void* p) : owner(p), index(0) {}
    virtual ~ArrayMemberIteratorImpl() {}
    void* owner;
    int index;
};
}

// FUNCTION: 0x007B67F0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    return new SmartData::ArrayMemberIteratorImpl<ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>>>((char*)this + 0xc);
}
