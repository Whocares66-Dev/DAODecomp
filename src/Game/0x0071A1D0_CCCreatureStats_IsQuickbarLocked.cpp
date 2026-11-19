class CreatureAbilities {
public:
    unsigned char GetByte_0xC();
};

class CCCreatureStats {
public:
    char pad0[0x1b4];
    CreatureAbilities* creatureAbilities;
    unsigned char IsQuickbarLocked();
};

// FUNCTION: 0x0071A1D0
unsigned char CCCreatureStats::IsQuickbarLocked() {
    unsigned char r = 0;
    if (creatureAbilities != 0) {
        r = creatureAbilities->GetByte_0xC();
    }
    return r;
}
