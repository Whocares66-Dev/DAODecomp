#include "SmartData/Attribute.h"
// Candidate for 0x006A2AD0 CCCreature::HasRangedWeapon.

#include "CRules.h"  // verified class header (tools/adopt.py)


#include "SlotItemLocation.h"




extern CRules* g_rules;

class CCCreature {
public:
    char pad0[0xBE0];
    SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> equipment;   // 0xBE0
    bool ForScript_IsHumanoid();
    int HasRangedWeapon();
};

// FUNCTION: 0x006A2AD0
int CCCreature::HasRangedWeapon()
{
    int result = 0;
    if (ForScript_IsHumanoid())
    {
        void* eq = equipment.Get();
        void* item = ((SlotItemLocation*)((char*)eq + 0x24))->ItemIn(result);
        if (item != 0)
        {
            int rank = result;
            if (g_rules != 0)
            {
                g_rules->GetInt(6, *(unsigned short*)((char*)item + 0x464), 0x12a02374, &rank);
                if (rank == 6)
                    result = result + 1;
                else if (rank == 5)
                    result = 1;
            }
        }
    }
    return result;
}
