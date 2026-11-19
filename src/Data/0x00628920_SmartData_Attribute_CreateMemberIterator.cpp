namespace ECBase {
template <class T>
class ECDynArray {};
}

class Alert;

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

class MemberIteratorImpl {
public:
    virtual ~MemberIteratorImpl();
};

template <class T>
class PointerArrayMemberIteratorImpl : public MemberIteratorImpl {
public:
    PointerArrayMemberIteratorImpl(void* owner) : owner(owner), index(0) {}
    void* owner;
    int index;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    virtual void vf00();
    void* CreateMemberIterator();
    int unk04[2];
    int value0C;
};
}

// FUNCTION: 0x00628920
template <>
void* SmartData::Attribute<ECBase::ECDynArray<Alert*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    return new SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Alert*>>(&value0C);
}
