class CCCombatData {
public:
    int pad0[2];
    unsigned char offHandDrawn;
    unsigned char mainHandDrawn;
    void SetWeaponsDrawn(unsigned char drawn, int which);
};

// FUNCTION: 0x007C33D0
void CCCombatData::SetWeaponsDrawn(unsigned char drawn, int which)
{
    switch (which) {
    case 0:
        offHandDrawn = drawn;
        mainHandDrawn = drawn;
        break;
    case 1:
        offHandDrawn = drawn;
        break;
    case 2:
        mainHandDrawn = drawn;
        break;
    }
}
