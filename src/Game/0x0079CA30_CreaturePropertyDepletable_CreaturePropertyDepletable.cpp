class DerivedFunctionality {
public:
    virtual ~DerivedFunctionality();
    int engineLink;
    void* owner;
    bool evaluating;
};

class CreatureProperty {
public:
    virtual void vf00() = 0;
    virtual ~CreatureProperty();
    virtual void* Clone(void* owner) = 0;
    virtual float GetTotal() = 0;
    virtual void SetBase(float value);
    virtual float GetBase();
    int pad0[0xE];
};

class CreaturePropertySimple : public CreatureProperty, public DerivedFunctionality {
public:
    CreaturePropertySimple(void* stats, int linkIndex);
    virtual void vf00();
    virtual ~CreaturePropertySimple();
    virtual void* Clone(void* stats);
    virtual float GetTotal();
    virtual void SetBase(float value);
    virtual float GetBase();
    float base;
    float baseAsCleared;
};

class CreaturePropertyAttribute : public CreaturePropertySimple {
public:
    CreaturePropertyAttribute(void* s, int l) : CreaturePropertySimple(s, l) {}
    virtual void* Clone(void* owner);
    virtual float GetTotal();
    float modifier;
    float modifierAsCleared;
};

class CreaturePropertyDepletable : public CreaturePropertyAttribute {
public:
    CreaturePropertyDepletable(void* stats, int linkIndex);
    virtual void* Clone(void* stats);
    virtual void SetBase(float value);
    float current;
    float currentAsCleared;
    int regenerationPropertyNonCombat;
    int regenerationPropertyNonCombatAsCleared;
    int regenerationPropertyCombat;
    int regenerationPropertyCombatAsCleared;
    bool noRegeneration;
    float minimumCurrent;
};

// FUNCTION: 0x0079CA30
CreaturePropertyDepletable::CreaturePropertyDepletable(void* stats, int linkIndex)
    : CreaturePropertyAttribute(stats, linkIndex)
{
    modifier = 0.0f;
    modifierAsCleared = 0.0f;
    regenerationPropertyNonCombat = 0;
    current = 0.0f;
    regenerationPropertyNonCombatAsCleared = 0;
    currentAsCleared = 0.0f;
    regenerationPropertyCombat = 0;
    regenerationPropertyCombatAsCleared = 0;
    minimumCurrent = 0.0f;
    noRegeneration = false;
}
