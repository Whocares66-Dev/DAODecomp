// Candidate for 0x0062AA20 CreatureAbilities::HasItemAbilitySource.

struct Stub {
    void* GetAddress_0xC();
};

namespace SmartData {
struct Attribute {
    char pad[0x1C];
    unsigned int Get();
};
}

class AbilityInstance {
public:
    char pad0[0xb8];
    SmartData::Attribute value;
    void* FindInList(int abilityId, void* instanceList, void* itemTag);
};

class CreatureAbilities {
public:
    char pad0[0x40];
    SmartData::Attribute spells;
    SmartData::Attribute talents;
    SmartData::Attribute skills;
    SmartData::Attribute itemAbilities;
    void* GetInstanceList(unsigned int abilityType);
    bool HasItemAbilitySource(int abilityId, void* itemTag, int itemId);
};

// FUNCTION: 0x0062AA20
bool CreatureAbilities::HasItemAbilitySource(int abilityId, void* itemTag, int itemId)
{
    AbilityInstance* ai = (AbilityInstance*)((AbilityInstance*)this)->FindInList(abilityId, ((Stub*)GetInstanceList(4))->GetAddress_0xC(), itemTag);
    if (ai != 0) {
        SmartData::Attribute* a = &ai->value;
        if (a->Get() != 0xffffffff) {
            int want = itemId;
            if (want == -1 || a->Get() == (unsigned int)want) {
                return true;
            }
        }
    }
    return false;
}
