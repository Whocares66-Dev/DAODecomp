class AbilityInstance;

namespace SmartData {
class PointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

class SubObject {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual unsigned int vf06(unsigned int a);
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* Get();
    unsigned int GetMemberId(unsigned int a);
};
}

// FUNCTION: 0x0060C0C0
template <>
unsigned int SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberId(unsigned int a)
{
    void* p = Get();
    if (p != 0) {
        SubObject* s = (SubObject*)((char*)p + 0x1c);
        return s->vf06(a);
    }
    return 0;
}
