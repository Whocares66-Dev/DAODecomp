#include <windows.h>

void* __cdecl operator_new(unsigned int size);

namespace ECBase {
class PRCOffer;
template <class T>
class ECDynArray {};
}

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T>
class PointerArrayMemberIteratorImpl {
public:
    PointerArrayMemberIteratorImpl(void* p) : owner(p), index(0) {}
    virtual ~PointerArrayMemberIteratorImpl() {}
    void* owner;
    int index;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void* CreateMemberIterator();
    int value0C;
};
}

// FUNCTION: 0x004ABCE0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ECBase::PRCOffer*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ECBase::PRCOffer*> > Impl;
    Impl* p = (Impl*)operator_new(0xc);
    if (p != 0) {
        p->SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ECBase::PRCOffer*> >::PointerArrayMemberIteratorImpl((char*)this + 0xc);
        return p;
    }
    return 0;
}
