#include "SmartData/ObserverNotification.h"
class Equipment;

class ItemLocation {
public:
    int GetItemCount();
};

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};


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
    virtual void Set(int value);
    ItemLocation* Get();
    int HasMember(unsigned int index);
};
}

// FUNCTION: 0x0073F840
template <>
int SmartData::Attribute<Equipment*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::HasMember(unsigned int index)
{
    ItemLocation* loc = Get();
    if (loc != 0) {
        return index < (unsigned int)loc->GetItemCount();
    }
    return 0;
}
