namespace ECBase {
class CodexEntry;
template <class T> class ECDynArray {
public:
    int pad[4];
};
}

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T>
class PointerArrayMemberIteratorImpl {
public:
    PointerArrayMemberIteratorImpl(void* owner) : owner(owner), index(0) {}
    virtual ~PointerArrayMemberIteratorImpl() {}
    void* owner;
    int index;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    int unk00[3];
    int value0C;
    void* CreateMemberIterator();
};
}

void* __cdecl operator_new(unsigned int size);

// FUNCTION: 0x006EF9A0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ECBase::CodexEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    return new SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ECBase::CodexEntry*> >((char*)this + 0xc);
}
