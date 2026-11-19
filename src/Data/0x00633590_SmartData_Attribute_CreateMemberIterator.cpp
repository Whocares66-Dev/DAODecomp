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

void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

// FUNCTION: 0x00633590
template <>
void* SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::ArrayMemberIteratorImpl<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>>> Impl;
    Impl* p = (Impl*)operator_new(12);
    if (p != 0) {
        return new (p) Impl((char*)this + 0xc);
    }
    return 0;
}
