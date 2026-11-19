// Candidate for 0x0062AF90 CreatureAbilities::FindInstance. Check: python tools/daocheck.py <this file>

struct Stub {
    void* GetAddress_0xC();
};

class ScriptBackend {
public:
    static unsigned int GetAbilityType(int abilityId, int flag);
};

class AbilityInstance {
public:
    void* FindInList(int abilityId, void* instanceList, void* itemTag);
};

class CreatureAbilities {
public:
    void* GetInstanceList(unsigned int abilityType);
    void* FindInstance(int abilityId, void* itemTag);
};

// FUNCTION: 0x0062AF90
void* CreatureAbilities::FindInstance(int abilityId, void* itemTag)
{
    unsigned int abilityType = ScriptBackend::GetAbilityType(abilityId, 0);
    if (abilityType == 0) {
        return 0;
    }
    return ((AbilityInstance*)this)->FindInList(abilityId, ((Stub*)GetInstanceList(abilityType))->GetAddress_0xC(), itemTag);
}
