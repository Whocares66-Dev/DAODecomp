class CCCreature {};
namespace SmartData {
class PointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
class IAttribute {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual int vf18(void* name);
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* Get();
    int GetMemberId(void* name);
};
}

// FUNCTION: 0x00700590
template <>
int SmartData::Attribute<CCCreature*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberId(void* name)
{
    char* g = (char*)Get();
    if (g != 0)
        return ((IAttribute*)(g + 0x34))->vf18(name);
    return 0;
}
