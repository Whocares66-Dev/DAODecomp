#include "SmartData/Attribute.h"
class CCItem {
public:
    int GetBaseItemType();
};

#include "SlotItemLocation.h"




class CCCombatData {
public:
    unsigned char WeaponsDrawn();
    float RangedSightOffset(SmartData::Attribute<char*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* param);
};

// FUNCTION: 0x007C3680
float CCCombatData::RangedSightOffset(SmartData::Attribute<char*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* param)
{
    float r = 0.0f;
    if (WeaponsDrawn()) {
        char* a = param->Get();
        CCItem* item = ((SlotItemLocation*)(a + 0x24))->ItemIn(0);
        if (item != 0) {
            int t = item->GetBaseItemType();
            if (t == 6) {
                r = 0.35f;
            } else if (t == 5) {
                r = 0.5f;
            }
        }
    }
    return r;
}
