#include "SmartData/Attribute.h"
class CCCreatureStats {
public:
    void RemoveAbility(int abilityId, int type, unsigned int sourceId, int mode);
};



class CCCreature {
public:
    int pad0[0x7C4 / 4];          // 0x000 - 0x7C3
    SmartData::Attribute<CCCreatureStats*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> stats;   // 0x7C4
    void RemoveAbility(int abilityId, unsigned int sourceId, unsigned char flag);
};

// FUNCTION: 0x006A8A40
void CCCreature::RemoveAbility(int abilityId, unsigned int sourceId, unsigned char flag)
{
    int mode = flag ? 2 : 3;
    stats.Get()->RemoveAbility(abilityId, 4, sourceId, mode);
}
