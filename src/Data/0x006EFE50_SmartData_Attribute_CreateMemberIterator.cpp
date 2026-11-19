namespace ECBase {
class ECDynArray {};
}

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

class MemberIteratorImpl {
public:
    virtual ~MemberIteratorImpl();
};

class PointerArrayMemberIteratorImpl : public MemberIteratorImpl {
public:
    PointerArrayMemberIteratorImpl(void* owner) : owner(owner), unk08(0) {}
    void* owner;
    int unk08;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
    char pad0[0xc];
};
}

// FUNCTION: 0x006EFE50
template <>
void* SmartData::Attribute<ECBase::ECDynArray, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    return new SmartData::PointerArrayMemberIteratorImpl((char*)this + 0xc);
}
