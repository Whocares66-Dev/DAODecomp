void* __cdecl operator_new(unsigned int size);

namespace ECBase {
class ECDynArray {};
}
class AbilityGUIInfo;

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

class PointerArrayMemberIteratorImpl {
public:
    PointerArrayMemberIteratorImpl(void* o) : owner(o), index(0) {}
    virtual ~PointerArrayMemberIteratorImpl() {}
    void* owner;
    int index;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
    char pad0[0x0c];
};
}

__forceinline void* operator new(unsigned int, void* p) { return p; }

// FUNCTION: 0x0062B8E0
template <>
void* SmartData::Attribute<ECBase::ECDynArray*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    SmartData::PointerArrayMemberIteratorImpl* p = (SmartData::PointerArrayMemberIteratorImpl*)operator_new(12);
    if (p != 0) {
        new (p) SmartData::PointerArrayMemberIteratorImpl((char*)this + 0x0c);
        return p;
    }
    return 0;
}
