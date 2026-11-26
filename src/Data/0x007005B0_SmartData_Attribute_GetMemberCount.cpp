#include "SmartData/ObserverNotification.h"
class CCCreature {};

namespace SmartData {
class PointerMemberLookup {};
class InternalStorage {};


class MemberObject {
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
    virtual int GetCount();
};

template <class T, class L, class S, class N>
class Attribute {
public:
    int GetMemberCount();
    char pad0[0xc];
    void* member;
};
}

// FUNCTION: 0x007005B0
template <>
int SmartData::Attribute<CCCreature*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberCount()
{
    char* m = (char*)member;
    if (m != 0) {
        return ((SmartData::MemberObject*)(m + 0x34))->GetCount();
    }
    return 0;
}
