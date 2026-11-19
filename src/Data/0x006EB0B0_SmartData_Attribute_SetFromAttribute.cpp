namespace std {
template <class T>
class numpunct {
public:
    short vfunction2();
};
}

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual int vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void Set(int value);
    bool SetFromAttribute(void* other);
};
}

// FUNCTION: 0x006EB0B0
template <>
bool SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromAttribute(void* other)
{
    int a = ((SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)other)->vf0E();
    int b = this->vf0E();
    if (b == a)
    {
        void** vt = *(void***)this;
        ((void (__thiscall*)(void*, short))vt[21])(this, ((std::numpunct<wchar_t>*)other)->vfunction2());
        return true;
    }
    return false;
}
