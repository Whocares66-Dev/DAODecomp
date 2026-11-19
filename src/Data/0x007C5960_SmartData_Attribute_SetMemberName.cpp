struct Stub {
    void* GetAddress_0xC();
};

namespace SmartData {
class PointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

class MemberSink {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05(unsigned int a, unsigned int b);
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void SetMemberName(unsigned int a, unsigned int b);
};
}

class CCCreature;

// FUNCTION: 0x007C5960
template <>
void SmartData::Attribute<CCCreature*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetMemberName(unsigned int a, unsigned int b)
{
    int* p = (int*)((Stub*)this)->GetAddress_0xC();
    if (*p != 0) {
        MemberSink* s = (MemberSink*)(*p + 0x34);
        s->vf05(a, b);
    }
}
