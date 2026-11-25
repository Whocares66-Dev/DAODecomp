#include "SmartData/Attribute.h"
class ItemLocation {
public:
    void* FindByTag(void* tag);
};



class CCCreature {
public:
    int pad0[0x7A0 / 4];
    SmartData::Attribute<::ItemLocation*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> equipment;   // 0x7A0
    SmartData::Attribute<::ItemLocation*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> inventory;   // 0x7B0
    void* FindItemByTag(void* tag);
};

// FUNCTION: 0x006A2E60
void* CCCreature::FindItemByTag(void* tag)
{
    void* result = inventory.Get()->FindByTag(tag);
    if (result == 0)
    {
        result = equipment.Get()->FindByTag(tag);
    }
    return result;
}
