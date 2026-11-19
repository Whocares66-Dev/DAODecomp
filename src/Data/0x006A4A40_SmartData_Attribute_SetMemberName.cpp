struct Stub {
    void* GetAddress_0xC();
};

namespace SmartData {
class PointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

class MemberNameSink {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void SetName(void* a, void* b);
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void SetMemberName(void* a, void* b);
};
}

struct AbilityInstance;

// FUNCTION: 0x006A4A40
template <>
void SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetMemberName(void* a, void* b)
{
    int* p = (int*)((Stub*)this)->GetAddress_0xC();
    if (*p != 0) {
        SmartData::MemberNameSink* sink = (SmartData::MemberNameSink*)(*p + 0x1c);
        sink->SetName(a, b);
    }
}
