struct Stub {
    void* GetAddress_0xC();
};

class AbilityInstance {};

namespace SmartData {
class PointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

class MemberObserver {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C(void* a, void* b);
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
    void AddMember(void* a, void* b);
};
}

// FUNCTION: 0x006A4C20
template <>
void SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::AddMember(void* a, void* b)
{
    int* p = (int*)((Stub*)this)->GetAddress_0xC();
    if (*p != 0) {
        MemberObserver* m = (MemberObserver*)(*p + 0x1c);
        m->vf0C(a, b);
    }
    this->vf24();
}
