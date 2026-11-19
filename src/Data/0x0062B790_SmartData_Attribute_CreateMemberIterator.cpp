namespace ECBase {
template <class T> class ECDynArray {};
}
class AbilityInstance {};

void* __cdecl operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* where) { return where; }

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

class MemberIteratorBase {
public:
    MemberIteratorBase(void* o) : owner(o) {}
    void* owner;
};

template <class T>
class PointerArrayMemberIteratorImpl : public MemberIteratorBase {
public:
    PointerArrayMemberIteratorImpl(void* o) : MemberIteratorBase(o), index(0) {}
    virtual ~PointerArrayMemberIteratorImpl() {}
    int index;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x0062B790
template <>
void* SmartData::Attribute<ECBase::ECDynArray<AbilityInstance*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<AbilityInstance*> >* p =
        (SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<AbilityInstance*> >*)operator_new(0xc);
    if (p != 0) {
        return new (p) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<AbilityInstance*> >((char*)this + 0xc);
    }
    return 0;
}
