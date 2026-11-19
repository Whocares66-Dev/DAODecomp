namespace std {
class wstring {
public:
    int pad[7];
};
}

struct Stub {
    void* GetAddress_0xC();
};

class CCCreature;

namespace SmartData {
class PointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

class MemberTable {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void RemoveMember(unsigned int key);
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
    void RemoveMember(unsigned int a);
};
}

// FUNCTION: 0x007C5930
template <>
void SmartData::Attribute<CCCreature*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::RemoveMember(unsigned int a)
{
    int* p = (int*)((Stub*)this)->GetAddress_0xC();
    if (*p != 0) {
        ((SmartData::MemberTable*)(*p + 0x34))->RemoveMember(a);
    }
    this->vf24();
}
