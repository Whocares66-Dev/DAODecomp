#include "SmartData/Attribute.h"
// Candidate for 0x0074E8E0 CCPlaceable::SetCurrentHealth.



class ItemLocation {
public:
    int GetItemCount();
};

class CCObject {
public:
    void SetObjectInteractive(unsigned char value);
};

// keeps its own CCPlaceable: C2118 negative subscript
class CCPlaceable {
public:
    char pad0[0x658];
    unsigned short state;
    char pad1[0x66C - 0x65A];
    int health;
    char pad2[0x678 - 0x670];
    SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> inventory;

    bool IsRemovedWhenDead();
    void ApplyWalkPatch(unsigned short state, int flag);
    void SetCollisionBlocking(bool blocking);
    void SetCurrentHealth(int health, int arg);
};

// FUNCTION: 0x0074E8E0
void CCPlaceable::SetCurrentHealth(int health, int arg)
{
    if (health > 0) {
        this->health = health;
        return;
    }
    ItemLocation* loc = (ItemLocation*)inventory.Get();
    if (loc->GetItemCount() == 0)
        ((CCObject*)this)->SetObjectInteractive(0);
    if (IsRemovedWhenDead()) {
        ApplyWalkPatch(state, 1);
        SetCollisionBlocking(false);
    }
    this->health = health;
}
