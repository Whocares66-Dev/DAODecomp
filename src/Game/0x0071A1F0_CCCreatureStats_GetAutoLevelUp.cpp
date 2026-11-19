namespace SmartData {
class Attribute {
public:
    unsigned int Get();
};
}

class CreatureAbilities {
public:
    char pad0[0x30];
    SmartData::Attribute attribute;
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
