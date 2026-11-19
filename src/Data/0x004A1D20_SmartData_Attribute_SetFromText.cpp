namespace std {
template <class C>
class numpunct {
public:
    unsigned short vfunction2();
};
}

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T>
void StringToValue(void* text, T* out);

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
    virtual void* Set(int value);
    void* SetFromText(void* text);
};
}

// FUNCTION: 0x004A1D20
template <>
void* SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    int value = ((std::numpunct<wchar_t>*)this)->vfunction2();
    SmartData::StringToValue<short>(text, (short*)&value);
    return this->Set(value);
}
