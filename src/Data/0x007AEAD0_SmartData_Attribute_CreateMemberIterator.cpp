class PartyTacticEntry {};

namespace ECBase {
template <class T> class ECDynArray {};
}

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T>
class PointerArrayMemberIteratorImpl {
public:
    virtual ~PointerArrayMemberIteratorImpl();
    void* target;
    int unk08;
    PointerArrayMemberIteratorImpl(void* p) : target(p), unk08(0) {}
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x007AEAD0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    return new SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PartyTacticEntry*> >((char*)this + 0x0c);
}
