class CCCreature {
public:
    void OnManaStaminaChanged(float oldValue);
    void OnHealthChanged(float oldValue, int flag);
};

class CCCreatureStats {
public:
    char pad0[0x5c];
    CCCreature* creature;
    char pad1[0x1b4 - 0x60];
    void* creatureAbilities;
    void NotifyPropertyChanged(int property, float oldValue, int flag);
};

// FUNCTION: 0x00719A00
void CCCreatureStats::NotifyPropertyChanged(int property, float oldValue, int flag) {
    CCCreature* c = creature;
    if (c != 0) {
        switch (property) {
        case 7:
            c->OnHealthChanged(oldValue, flag);
            break;
        case 8:
            c->OnManaStaminaChanged(oldValue);
            break;
        }
    }
}
