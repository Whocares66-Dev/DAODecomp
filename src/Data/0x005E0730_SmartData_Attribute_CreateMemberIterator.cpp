namespace ECBase {
template <class T> class ECDynArray {};
class ECString {};
}

namespace SmartData {
class NoMemberLookup {};
class IndexedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T>
class ArrayMemberIteratorImpl {
public:
    virtual ~ArrayMemberIteratorImpl() {}
    ArrayMemberIteratorImpl(void* owner) : container(owner), index(0) {}
    void* container;
    int index;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
};
}

void* __cdecl operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* where) { return where; }

// FUNCTION: 0x005E0730
template <>
void* SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    SmartData::ArrayMemberIteratorImpl<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> > >* p =
        (SmartData::ArrayMemberIteratorImpl<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> > >*)operator_new(12);
    if (p != 0) {
        new (p) SmartData::ArrayMemberIteratorImpl<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> > >((char*)this + 0xc);
        return p;
    }
    return 0;
}
