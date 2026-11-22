#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)
void* operator_new(unsigned int size);

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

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
    int unk04[2];
    int value0C;
};
}

__forceinline void* operator new(unsigned int, void* p) { return p; }

// FUNCTION: 0x007C3E80
template <>
void* SmartData::Attribute<ECBase::ECDynArray<CCWayPoint*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    void* p = operator_new(12);
    if (p != 0) {
        typedef PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCWayPoint*> > Iterator;
        Iterator* iterator = (Iterator*)p;
        iterator->view = (ECBase::ECDynArray<CCWayPoint*>*)((char*)this + 0xc);
        new (iterator) Iterator;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}
