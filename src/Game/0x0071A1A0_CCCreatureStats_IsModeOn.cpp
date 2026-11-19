namespace SmartData {
    class Attribute {
    public:
        unsigned int Get();
    };
}

class CreatureAbilities {
public:
    void* FindInstance(int abilityId, void* itemTag);
};

class CCCreatureStats {
public:
    char pad0[0x1b4];
    CreatureAbilities* creatureAbilities;
    unsigned int IsModeOn(int ability);
};

// FUNCTION: 0x0071A1A0
unsigned int CCCreatureStats::IsModeOn(int ability) {
    if (creatureAbilities != 0) {
        void* inst = creatureAbilities->FindInstance(ability, 0);
        if (inst != 0) {
            return ((SmartData::Attribute*)((char*)inst + 0x68))->Get();
        }
    }
    return 0xffffffff;
}
