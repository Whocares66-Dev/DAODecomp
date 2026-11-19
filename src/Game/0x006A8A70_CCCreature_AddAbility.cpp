namespace SmartData {
template<class T> struct Attribute {
    T Get();
};
}

class CCCreatureStats {
public:
    void AddAbility(int abilityId, int a2, int a3);
};

class CCCreature {
public:
    int pad0[0x7C4 / 4];
    SmartData::Attribute<CCCreatureStats*> stats;  // 0x7C4
    void AddAbility(int abilityId, void* sourceObject);
};

// FUNCTION: 0x006A8A70
void CCCreature::AddAbility(int abilityId, void* sourceObject)
{
    int v = ((SmartData::Attribute<int>*)((char*)sourceObject + 4))->Get();
    stats.Get()->AddAbility(abilityId, 4, v);
}
