#include "SmartData/ObserverNotification.h"
class CCCreature;

namespace SmartData {
class PointerMemberLookup {};
class InternalStorage {};

class Target {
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
    virtual void vf11();
    virtual void vf12();
    virtual int vf13();
};

class Node {
public:
    char pad0[0x34];
    Target target;
};

template <class T, class L, class S, class N>
class Attribute;

template <>
class Attribute<CCCreature*, PointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    char pad0[0xc];
    Node* node;
    int vfunction20();
};
}

// FUNCTION: 0x007005D0
int SmartData::Attribute<CCCreature*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::vfunction20()
{
    Node* p = node;
    if (p != 0)
        return p->target.vf13();
    return 0;
}
