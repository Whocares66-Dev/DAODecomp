class AbilityInstance;

namespace SmartData {
class PointerMemberLookup {};
class IndexedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute;
}

namespace ECBase {
template <class T>
class ECDynArray {};
}

namespace SmartData {
template <class T, class L, class S, class N>
class Attribute {
public:
    char pad0[0xc];
    void* CreateMemberIterator();
};

template <class T>
class ArrayMemberIteratorImpl {
public:
    ArrayMemberIteratorImpl(void* owner) : unk04(owner), unk08(0) {}
    virtual ~ArrayMemberIteratorImpl() {}
    void* unk04;
    int unk08;
};
}

// FUNCTION: 0x0062BB60
template <>
void* SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    return new SmartData::ArrayMemberIteratorImpl<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> > >((char*)this + 0xc);
}
