extern int g_emptyString;

class AbilityInstance;

namespace SmartData {
class PointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

class MemberNameSource {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void* GetMemberName(unsigned int index);
};

class AbilityInstanceStub {
public:
    char pad0[0x1c];
    MemberNameSource source;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    AbilityInstanceStub* Get();
    void* GetMemberName(unsigned int index);
};
}

// FUNCTION: 0x0075A0A0
template <>
void* SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int index)
{
    SmartData::AbilityInstanceStub* p = Get();
    if (p != 0) {
        return p->source.GetMemberName(index);
    }
    return &g_emptyString;
}
