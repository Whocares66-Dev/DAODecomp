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
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void* Set(float value);
    void SetFromText(void* text);
};
}

struct Stub {
    static float GetFloat_0xC();
};

namespace String {
    void __cdecl ToFloat(void* text, float* out);
}

// FUNCTION: 0x005E60A0
template <>
void SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    float v = Stub::GetFloat_0xC();
    String::ToFloat(text, &v);
    this->Set(v);
}
