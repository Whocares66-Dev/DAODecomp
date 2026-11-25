#include "SmartData/Attribute.h"
#include "Stub.h"

class BackpackSortTarget {
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void vslot8();
    virtual void vslot9();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    virtual void vslot20();
    virtual void SetSort(int sort);
};

class BackpackOwner {
public:
    char pad0[0x38];
    BackpackSortTarget sub;
};

class Inventory {
public:
    char pad0[8];
};

class CCParty {
public:
    char pad0[0x20c];
    Inventory* inventory;
    void SetBackpackSort(int sort);
};

// FUNCTION: 0x00630380
void CCParty::SetBackpackSort(int sort)
{
    if (this->inventory != 0) {
        SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* attr = (SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)this->inventory + 8);
        if (attr->Get()) {
            Stub* stub = (Stub*)attr;
            BackpackOwner* owner = *(BackpackOwner**)stub->GetAddress_0xC();
            owner->sub.SetSort(sort);
        }
    }
}
