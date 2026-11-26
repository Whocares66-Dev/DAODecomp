#include "SmartData/ObserverNotification.h"
extern int g_emptyString;

class CCCreature;

namespace SmartData {
class PointerMemberLookup {};
class InternalStorage {};


class MemberNameSource {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void* GetMemberName(unsigned int key);
};

template <class T, class L, class S, class N>
class Attribute {
public:
    int Get();
    void* GetMemberName(unsigned int key);
};
}

// FUNCTION: 0x007C55F0
template <>
void* SmartData::Attribute<CCCreature*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    int obj = Get();
    if (obj != 0) {
        return ((SmartData::MemberNameSource*)(obj + 0x34))->GetMemberName(key);
    }
    return &g_emptyString;
}
