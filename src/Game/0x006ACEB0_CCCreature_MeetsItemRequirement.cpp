class CCItem;
class CCParty;
class CCCreature;
class CCCreatureStats;
class CreatureProperties;

namespace SmartData {
template<class T> class Attribute {
public:
    int pad[4];
    T Get();
};
}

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

class CCItem {
public:
    void GetRequirement(int index, int* prop, float* value, CCCreature* creature);
};

class CCCreature {
public:
    char pad0[4];
    SmartData::Attribute<unsigned int> attr4;               // 0x004
    char pad1[0x7C4 - 0x14];
    SmartData::Attribute<CCCreatureStats*> stats;           // 0x7C4

    CCParty* GetParty();
    bool MeetsItemRequirement(CCItem* item, float param2);
};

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
        result = !(GetParty() != 0 && GetParty()->IsInPartyPool(attr4.Get())) || (param2 < 1e-6f) || (local <= param2);
    }
    return result;
}
