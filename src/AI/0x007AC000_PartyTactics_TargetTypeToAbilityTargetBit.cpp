class PartyTactics {
public:
    static unsigned int TargetTypeToAbilityTargetBit(unsigned int targetType);
};

// FUNCTION: 0x007AC000
unsigned int PartyTactics::TargetTypeToAbilityTargetBit(unsigned int targetType)
{
    unsigned int result = 2;
    if (targetType == 1) {
        return 1;
    }
    if (targetType == 3) {
        result = 4;
    }
    return result;
}
