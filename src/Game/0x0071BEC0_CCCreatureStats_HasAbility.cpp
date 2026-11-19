class Core {
public:
    template<class T> bool VectorContains(T* value);
};

class ScriptBackend {
public:
    static int GetAbilityType(unsigned int ability, int abilityType);
};

class CCCreatureStats {
public:
    Core* GetAbilityVector(int abilityType);
    bool HasAbility(unsigned int ability, int abilityType);
};

// FUNCTION: 0x0071BEC0
bool CCCreatureStats::HasAbility(unsigned int ability, int abilityType) {
    int t = ScriptBackend::GetAbilityType(ability, abilityType);
    Core* v = GetAbilityVector(t);
    return v->VectorContains<unsigned int>(&ability);
}
