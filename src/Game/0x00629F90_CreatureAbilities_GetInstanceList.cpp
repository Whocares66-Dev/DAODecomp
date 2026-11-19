// Candidate for 0x00629F90 CreatureAbilities::GetInstanceList.

namespace SmartData {
struct Attribute {
    char pad[0x1C];
};
}

class CreatureAbilities {
public:
    char pad0[0x40];
    SmartData::Attribute spells;
    SmartData::Attribute talents;
    SmartData::Attribute skills;
    SmartData::Attribute itemAbilities;
    void* GetInstanceList(unsigned int abilityType);
};

// FUNCTION: 0x00629F90
void* CreatureAbilities::GetInstanceList(unsigned int abilityType)
{
    switch (abilityType) {
    case 3:
        return &this->skills;
    case 2:
        return &this->spells;
    case 4:
        return &this->itemAbilities;
    case 1:
        return &this->talents;
    default:
        return &this->talents;
    }
}
