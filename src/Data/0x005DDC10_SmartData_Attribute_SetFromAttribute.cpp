struct Stub {
    float GetFloat_0xC();
};

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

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
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual unsigned int vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54(float v);
    bool SetFromAttribute(void* other);
};
}

// FUNCTION: 0x005DDC10
template <>
bool SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromAttribute(void* other)
{
    typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Self;
    unsigned int a = ((Self*)other)->vf38();
    if (this->vf38() == a)
    {
        void** vt = *(void***)this;
        ((void (__thiscall*)(void*, float))vt[21])(this, ((Stub*)other)->GetFloat_0xC());
        return true;
    }
    return false;
}
