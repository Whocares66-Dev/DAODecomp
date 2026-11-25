#include "SmartData/Attribute.h"
class ItemLocation {
public:
    int GetItemCount();
};

class CCPlaceable {
public:
    virtual ~CCPlaceable();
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
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual unsigned char ShouldShowInteractiveEffect();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual short GetAction(unsigned int param_1);
    int pad0[(0x42C - 4) / 4];
    unsigned char interactive;
    char pad1[0x678 - 0x42D];
    SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> inventory;
};

// FUNCTION: 0x0074E940
unsigned char CCPlaceable::ShouldShowInteractiveEffect()
{
    bool result = false;
    if (interactive != result)
    {
        ItemLocation* loc = (ItemLocation*)inventory.Get();
        if (loc->GetItemCount() != 0)
        {
            int act = (unsigned short)GetAction(0);
            if (act == 11 || act == 3)
                result = true;
            else
                result = false;
        }
    }
    return result;
}
