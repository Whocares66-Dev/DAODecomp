namespace std {
class wstring {
public:
    int pad[7];
};
}

namespace ECBase {
template <class T>
class ECDynArray {
public:
    int pad[4];
};
}

struct MapTravelPoint {};

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T>
class PointerArrayMemberIteratorImpl {
public:
    PointerArrayMemberIteratorImpl(void* p) : ptr(p), unk08(0) {}
    virtual ~PointerArrayMemberIteratorImpl() {}
    void* ptr;
    int unk08;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    char pad0[0xc];
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x007C6A60
template <>
void* SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    return new SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<MapTravelPoint*> >((char*)this + 0xc);
}
