void* __cdecl operator_new(unsigned int size);

namespace ECBase {
template <class T>
class ECDynArray {
public:
    int pad[4];
};
}

namespace SmartData {
class NoMemberLookup {};
class IndexedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T>
class ArrayMemberIteratorImpl {
public:
    ArrayMemberIteratorImpl(void* owner) : owner(owner), index(0) {}
    virtual ~ArrayMemberIteratorImpl() {}
    void* owner;
    int index;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    int unk00[3];
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x006B0100
template <>
void* SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    return new SmartData::ArrayMemberIteratorImpl<ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>>>((char*)this + 0xc);
}
