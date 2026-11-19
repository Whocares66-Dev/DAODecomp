namespace SmartData {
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
    virtual void Set(int value);
    unsigned short vfunction2();
    void SetFromText(void* text);
};
}

namespace Convert {
void __cdecl StringToUint16(void* text, unsigned short* outValue);
}

// FUNCTION: 0x006F5C20
void SmartData::Attribute::SetFromText(void* text)
{
    unsigned int value = vfunction2();
    Convert::StringToUint16(text, (unsigned short*)&value);
    Set(value);
}
