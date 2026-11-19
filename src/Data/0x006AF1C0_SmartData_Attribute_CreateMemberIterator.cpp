void* __cdecl operator_new(unsigned int size);

__forceinline void* operator new(unsigned int, void* p) { return p; }

namespace ECBase {
template <class T>
class ECDynArray {
public:
    char pad[0xc];
};
}

class EffectGUIInfo {};

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T>
class PointerArrayMemberIteratorImpl {
public:
    PointerArrayMemberIteratorImpl(void* owner) : unk04(owner), unk08(0) {}
    virtual ~PointerArrayMemberIteratorImpl() {}
    void* unk04;
    int unk08;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    char pad0[0xc];
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x006AF1C0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    void* p = operator_new(0xc);
    if (p != 0) {
        new (p) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<EffectGUIInfo*> >((char*)this + 0xc);
        return p;
    }
    return 0;
}
