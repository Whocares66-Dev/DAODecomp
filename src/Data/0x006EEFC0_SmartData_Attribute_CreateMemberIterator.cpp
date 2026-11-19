void* __cdecl operator_new(unsigned int size);

namespace ECBase {
template <class T> class ECDynArray {};
}
class CodexGroup {};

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
    PointerArrayMemberIteratorImpl(void* p) : pos(p), extra(0) {}
    void* pos;
    int extra;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x006EEFC0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<CodexGroup*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    return new PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CodexGroup*> >((char*)this + 0xc);
}
