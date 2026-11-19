class AbilityInstance {
public:
    char pad0[0x1c];
};

namespace SmartData {
class SmartObjectBase {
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
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void* vf4C();
};

class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    char pad0[0xc];
    T owner;
    void* GetOwner();
};
}

// FUNCTION: 0x006A4590
template <>
void* SmartData::Attribute<AbilityInstance*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    AbilityInstance* o = owner;
    if (o != 0) {
        return ((SmartData::SmartObjectBase*)((char*)o + 0x1c))->vf4C();
    }
    return 0;
}
