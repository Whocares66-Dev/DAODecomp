#include "SmartData/ObserverNotification.h"
class AbilityInstance;

namespace SmartData {
class PointerMemberLookup {};
class InternalStorage {};


class MemberIteratorSource {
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

class MemberOwner {
public:
    char pad0[0x1c];
    MemberIteratorSource source;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    char pad0[0xc];
    MemberOwner* owner;
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x00759FE0
template <>
void* SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    MemberOwner* o = owner;
    if (o != 0)
        return o->source.CreateMemberIterator();
    return 0;
}
