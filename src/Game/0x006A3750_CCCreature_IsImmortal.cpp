class CCObject {
public:
    int GetCurrentCommandType();
};

class CCCreature : public CCObject {
public:
    int pad0[0x2C0 / 4];
    int immortal;
    int IsImmortal();
};

// FUNCTION: 0x006A3750
int CCCreature::IsImmortal()
{
    bool isType = GetCurrentCommandType() == 0x26;
    if (immortal != 0 || isType)
        return 1;
    return 0;
}
