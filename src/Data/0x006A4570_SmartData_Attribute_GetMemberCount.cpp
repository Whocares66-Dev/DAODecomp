class AbilityInstance {};

namespace SmartData {
class PointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

class MemberBase {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual int vf40();
};

class Owner {
public:
    char pad0[0x1C];
    MemberBase sub;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    char pad0[0xC];
    Owner* unk0C;
    int GetMemberCount();
};
}

// FUNCTION: 0x006A4570
template <>
int SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberCount()
{
    Owner* p = unk0C;
    if (p != 0)
        return p->sub.vf40();
    return 0;
}
