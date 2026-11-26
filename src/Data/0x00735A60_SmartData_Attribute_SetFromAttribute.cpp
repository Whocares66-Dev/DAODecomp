#include "SmartData/ObserverNotification.h"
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
    virtual int vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54(float v);
    float Get();
    bool SetFromAttribute(void* other);
};
}

// FUNCTION: 0x00735A60
template <>
bool SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage, SmartData::ObserverNotification>::SetFromAttribute(void* other)
{
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage, SmartData::ObserverNotification>* o =
        (SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage, SmartData::ObserverNotification>*)other;
    int a = o->vf38();
    int b = this->vf38();
    if (b == a) {
        this->vf54(o->Get());
        return true;
    }
    return false;
}
