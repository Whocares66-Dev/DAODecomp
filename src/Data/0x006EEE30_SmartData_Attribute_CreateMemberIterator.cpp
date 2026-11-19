namespace ECBase {
template <class T>
class ECDynArray {};
}

class PlotGroup;

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T>
class PointerArrayMemberIteratorImpl {
public:
    PointerArrayMemberIteratorImpl(void* owner) : owner(owner), unk8(0) {}
    virtual ~PointerArrayMemberIteratorImpl() {}
    void* owner;
    int unk8;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
};
}

void* __cdecl operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* where) { return where; }

// FUNCTION: 0x006EEE30
template <>
void* SmartData::Attribute<ECBase::ECDynArray<PlotGroup*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PlotGroup*> > Impl;
    Impl* p = (Impl*)operator_new(12);
    if (p != 0) {
        return new (p) Impl((char*)this + 0xc);
    }
    return 0;
}
