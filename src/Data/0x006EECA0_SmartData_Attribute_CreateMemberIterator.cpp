class JournalEntry;

namespace ECBase {
template <class T> class ECDynArray {};
}

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

class MemberIteratorImpl {
public:
    virtual ~MemberIteratorImpl() {}
};

template <class T>
class PointerArrayMemberIteratorImpl : public MemberIteratorImpl {
public:
    PointerArrayMemberIteratorImpl(void* o) : owner(o), unk8(0) {}
    void* owner;
    int unk8;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    int unk00[3];
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x006EECA0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<JournalEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    return new SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<JournalEntry*> >((char*)this + 0xc);
}
