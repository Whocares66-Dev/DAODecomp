#include "SmartData/Attribute.h"
// Candidate for 0x006A8860 CCCreature::CanPerformPlaceableAction.

class CCCreatureStats;



class CCCreatureStats {
public:
    bool HasAbility(unsigned int ability, int abilityType);
};

class ItemLocation {
public:
    void* FindByTag(void* tag);
};

// keeps its own CCPlaceable: C2118 negative subscript
class CCPlaceable {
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
    virtual void vf94();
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
    char pad0[0x574 - 4];
    void* keyName;  // 0x574 (wstring tag)
    char pad1[0x5E0 - 0x578];
    int pickLock;   // 0x5E0
    int keyRequired;  // 0x5E4
    void RefreshActionLabels(bool enabled);
};

class CCCreature {
public:
    char pad0[0x7C4];
    SmartData::Attribute<CCCreatureStats*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> stats;      // 0x7C4
    char pad1[0xBF0 - 0x7D4];
    SmartData::Attribute<CCCreatureStats*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> inventory;  // 0xBF0
    bool CanPerformPlaceableAction(CCPlaceable* placeable);
};

// FUNCTION: 0x006A8860
bool CCCreature::CanPerformPlaceableAction(CCPlaceable* placeable)
{
    bool enabled;
    if (placeable->GetAction(0) != 3)
    {
        enabled = true;
    }
    else
    {
        enabled = false;
        if (placeable->keyRequired == 0 && placeable->pickLock < 10000)
        {
            CCCreatureStats* s = stats.Get();
            enabled = s->HasAbility(0xfb4, 0);
        }
        if (!enabled)
        {
            enabled = ((ItemLocation*)inventory.Get())->FindByTag(&placeable->keyName) != 0;
        }
    }
    placeable->RefreshActionLabels(enabled);
    return enabled;
}
