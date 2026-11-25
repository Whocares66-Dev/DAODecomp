#include "SmartData/Attribute.h"
class CreatureAbilities {
public:
    char pad0[0x30];
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attribute;
};

class CCCreatureStats {
public:
    char pad0[0x1b4];
    CreatureAbilities* creatureAbilities;
    unsigned int GetAutoLevelUp();
};

// FUNCTION: 0x0071A1F0
unsigned int CCCreatureStats::GetAutoLevelUp() {
    if (creatureAbilities != 0) {
        return creatureAbilities->attribute.Get();
    }
    return 0;
}
