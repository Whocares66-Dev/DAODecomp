#include "SmartData/ObserverNotification.h"
namespace String {
void __cdecl ToFloat(void* text, float* out);
}

namespace SmartData {
class NoMemberLookup {};
class CustomStorage {};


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
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54(float v);
    float Get();
    void SetFromText(void* text);
};
}

// FUNCTION: 0x0073B300
template <>
void SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    float v = Get();
    String::ToFloat(text, &v);
    vf54(v);
}
