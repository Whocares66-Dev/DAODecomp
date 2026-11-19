class CreaturePropertyDepletable {
public:
    char pad0[0x64];
    int regenerationPropertyNonCombat;
    int pad1;
    int regenerationPropertyCombat;
    int pad2[(0x74 - 0x70) / 4];
    bool noRegeneration;
    void SetRegenerationParameter(int kind, int value);
};

// FUNCTION: 0x0079C4D0
void CreaturePropertyDepletable::SetRegenerationParameter(int kind, int value)
{
    if (kind == 0) {
        regenerationPropertyNonCombat = value;
        return;
    }
    if (kind == 1) {
        regenerationPropertyCombat = value;
        return;
    }
    if (kind == 2) {
        noRegeneration = value != 0;
    }
}
