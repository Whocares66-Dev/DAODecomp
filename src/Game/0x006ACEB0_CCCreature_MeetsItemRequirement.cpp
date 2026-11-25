#include "CCItem.h"
class CCItem;
class CCParty;
class CCCreature;
class CCCreatureStats;
class CreatureProperties;


class CreatureProperties {
public:
    float GetTotal(int prop);
};

class CCParty {
public:
    int IsInPartyPool(unsigned int value);
};

class CCCreatureStats {
public:
    char pad0[0x190];
};


#include "CCCreature.h"


// FUNCTION: 0x006ACEB0
bool CCCreature::MeetsItemRequirement(CCItem* item, float param2)
{
    bool result = false;
    if (item != 0)
    {
        float local = 0.0f;
        int prop = 0;
        item->GetRequirement(*(int*)&param2, &prop, &local, this);
        CCCreatureStats* s = stats.Get();
        param2 = ((CreatureProperties*)((char*)s + 0x190))->GetTotal(prop);
        result = !(GetParty() != 0 && GetParty()->IsInPartyPool(CGameObject_data.Get())) || (param2 < 1e-6f) || (local <= param2);
    }
    return result;
}
