class CreatureProperty {
public:
    int pad0[11];
    float minimum;
    float minimumAsCleared;
    float maximum;
    float maximumAsCleared;
    void ClearModified();
};

__declspec(noinline) void CreatureProperty::ClearModified()
{
    minimumAsCleared = minimum;
    maximumAsCleared = maximum;
}

class CreaturePropertySimple : public CreatureProperty {
public:
    int pad1[4];
    float base;
    float baseAsCleared;
    void ClearModified();
};

__declspec(noinline) void CreaturePropertySimple::ClearModified() {
    CreatureProperty::ClearModified();
    baseAsCleared = base;
}

class CreaturePropertyAttribute : public CreaturePropertySimple {
public:
    float modifier;
    float modifierAsCleared;
    void ClearModified();
};

__declspec(noinline) void CreaturePropertyAttribute::ClearModified()
{
    CreaturePropertySimple::ClearModified();
    modifierAsCleared = modifier;
}

class CreaturePropertyDepletable : public CreaturePropertyAttribute {
public:
    float current;                               // +0x5C
    float currentAsCleared;                      // +0x60
    int regenerationPropertyNonCombat;           // +0x64
    int regenerationPropertyNonCombatAsCleared;  // +0x68
    int regenerationPropertyCombat;              // +0x6C
    int regenerationPropertyCombatAsCleared;     // +0x70

    void ClearModified();
};

// FUNCTION: 0x0079C540
void CreaturePropertyDepletable::ClearModified()
{
    CreaturePropertyAttribute::ClearModified();
    currentAsCleared = current;
    regenerationPropertyNonCombatAsCleared = regenerationPropertyNonCombat;
    regenerationPropertyCombatAsCleared = regenerationPropertyCombat;
}
