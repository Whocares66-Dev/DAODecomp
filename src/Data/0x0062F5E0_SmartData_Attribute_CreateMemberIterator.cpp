namespace SmartData {
class PointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

class MemberIterSource {
public:
    virtual void* vf00();
    virtual void* vf01();
    virtual void* vf02();
    virtual void* vf03();
    virtual void* vf04();
    virtual void* vf05();
    virtual void* vf06();
    virtual void* vf07();
    virtual void* vf08();
    virtual void* vf09();
    virtual void* vf0A();
    virtual void* vf0B();
    virtual void* vf0C();
    virtual void* vf0D();
    virtual void* vf0E();
    virtual void* vf0F();
    virtual void* vf10();
    virtual void* vf11();
};

struct MemberHolder {
    char pad0[0x34];
    MemberIterSource sub;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    char pad0[0xc];
    MemberHolder* unk0C;
    void* CreateMemberIterator();
};
}

class CCCreature;

// FUNCTION: 0x0062F5E0
template <>
void* SmartData::Attribute<CCCreature*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    MemberHolder* h = unk0C;
    if (h != 0) {
        return h->sub.vf11();
    }
    return 0;
}
