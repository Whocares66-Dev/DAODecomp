#include "SmartData/ArrayMemberIteratorImpl.h"
void* operator_new(unsigned int size);
inline void* operator new(unsigned int size, SmartData::UIntArray* c) throw() {
    SmartData::ArrayMemberIteratorImpl<SmartData::UIntArray>* p =
        (SmartData::ArrayMemberIteratorImpl<SmartData::UIntArray>*)operator_new(size);
    if (p) p->container = c;
    return p;
}

namespace SmartData {
class IndexedMemberLookup;

template <>
class Attribute<UIntArray, IndexedMemberLookup, InternalStorage, ObserverNotification> {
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
};
}

// FUNCTION: 0x0076A220
void* SmartData::Attribute<SmartData::UIntArray, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    SmartData::ArrayMemberIteratorImpl<SmartData::UIntArray>* p =
        new ((SmartData::UIntArray*)((char*)this + 0xc)) SmartData::ArrayMemberIteratorImpl<SmartData::UIntArray>;
    if (p) {


        p->index = 0;
    }
    return p;
}


