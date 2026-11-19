namespace std {
class wstring {
public:
    int pad[7];
};
}

struct Stub {
    void* GetAddress_0xC();
};

class AbilityInstance;

namespace SmartData {
class PointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

class MemberHolder {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10(void* a);
};

template <class T, class L, class S, class N>
class Attribute {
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
    void RemoveMember(void* a);
};
}

// FUNCTION: 0x006A4A10
template <>
void SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::RemoveMember(void* a)
{
    int* piVar1 = (int*)((Stub*)this)->GetAddress_0xC();
    if (*piVar1 != 0) {
        ((MemberHolder*)(*piVar1 + 0x1c))->vf10(a);
    }
    this->vf24();
}
