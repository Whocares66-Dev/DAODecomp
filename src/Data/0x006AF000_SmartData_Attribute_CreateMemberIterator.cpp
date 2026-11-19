void* __cdecl operator_new(unsigned int size);

namespace ECBase {
template <class T> class ECDynArray {
public:
    int pad[4];
};
}

class ClassRank;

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
    PointerArrayMemberIteratorImpl(void* p) : owner(p), index(0) {}
    void* owner;
    int index;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x006AF000
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ClassRank*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    return new SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ClassRank*>>((char*)this + 0xc);
}
