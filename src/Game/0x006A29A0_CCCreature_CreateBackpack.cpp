#include "SmartData/Attribute.h"
// Candidate for 0x006A29A0 CCCreature::CreateBackpack.



class Inventory {
public:
    Inventory(unsigned int ownerId, int arg2, int arg3);
    int pad0[0x54 / 4];
};

class InventoryAttribute {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void Set(Inventory* value);
};

class CCCreature {
public:
    char pad0[0xBF0];
    InventoryAttribute inventory;  // 0xBF0
    void CreateBackpack();
};

__forceinline unsigned int CreatureOwnerId(CCCreature* c)
{
    return ((SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)c + 4))->Get();
}

// FUNCTION: 0x006A29A0
void CCCreature::CreateBackpack()
{
    Inventory* inv = 0;
    inv = new Inventory(CreatureOwnerId(this), 9, 12);
    inventory.Set(inv);
}
