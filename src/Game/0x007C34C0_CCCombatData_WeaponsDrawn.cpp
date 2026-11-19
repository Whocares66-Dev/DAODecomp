class CCCombatData {
public:
    char pad0[8];
    unsigned char mainHandDrawn;
    unsigned char offHandDrawn;
    char pad1[0x12];
    int combatState;
    unsigned char WeaponsDrawn();
};

// FUNCTION: 0x007C34C0
unsigned char CCCombatData::WeaponsDrawn()
{
    unsigned char result = 0;
    switch (combatState) {
    case -1:
    case 0:
    case 2:
        result = mainHandDrawn;
        break;
    case 1:
    case 3:
        if (mainHandDrawn != 0 && offHandDrawn != 0) {
            return 1;
        }
        return 0;
    }
    return result;
}
