void* __cdecl operator_new(unsigned int size);

namespace ECBase {
class ConversationLine;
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
    PointerArrayMemberIteratorImpl(void* o) : owner(o), index(0) {}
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

// FUNCTION: 0x006EFB30
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ECBase::ConversationLine*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ECBase::ConversationLine*> > Impl;
    Impl* p = (Impl*)operator_new(12);
    if (p != 0) {
        p->Impl::PointerArrayMemberIteratorImpl((char*)this + 0xc);
        return p;
    }
    return 0;
}
