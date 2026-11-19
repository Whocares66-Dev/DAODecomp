class CreaturePropertyAttribute {
public:
    virtual void vf00();
    bool IsModified();
};

__declspec(noinline) bool CreaturePropertyAttribute::IsModified()
{
    return false;
}

class CreaturePropertyDepletable : public CreaturePropertyAttribute {
public:
    virtual void vf00();
    virtual ~CreaturePropertyDepletable();
    virtual void* Clone(void* stats);
    virtual float GetTotal();
    virtual void SetBase(float value);
    virtual float GetBase();
    virtual float GetModifier();
    virtual void AddModifier(float value);
    virtual void SetModifier(float value);
    virtual float GetCurrent();
    virtual void AddCurrent(float value);
    virtual void SetCurrent(float value);
    int pad0[(0x54 - 0x4) / 4];
    float modifier;
    float modifierAsCleared;
    float current;
    float currentAsCleared;
    int regenerationPropertyNonCombat;
    int regenerationPropertyNonCombatAsCleared;
    int regenerationPropertyCombat;
    int regenerationPropertyCombatAsCleared;
    bool IsModified();
};

// FUNCTION: 0x0079C510
bool CreaturePropertyDepletable::IsModified()
{
    if (CreaturePropertyAttribute::IsModified())
        return true;
    if (current == currentAsCleared
        && regenerationPropertyNonCombat == regenerationPropertyNonCombatAsCleared
        && regenerationPropertyCombat == regenerationPropertyCombatAsCleared)
        return false;
    return true;
}
