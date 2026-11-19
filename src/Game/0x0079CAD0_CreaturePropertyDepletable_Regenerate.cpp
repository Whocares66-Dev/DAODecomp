class CreatureProperties {
public:
    float GetTotal(int which);
};

class CreaturePropertyDepletable {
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
    virtual void SetMinimumCurrent(float value);
    virtual void Regenerate(int param_1);
    int pad0[(0x44 - 4) / 4];
    CreatureProperties* unk44;
    int pad1[(0x64 - 0x48) / 4];
    int regenerationPropertyNonCombat;
    int regenerationPropertyNonCombatAsCleared;
    int regenerationPropertyCombat;
    int regenerationPropertyCombatAsCleared;
    bool noRegeneration;
};

// FUNCTION: 0x0079CAD0
void CreaturePropertyDepletable::Regenerate(int param_1)
{
    CreatureProperties* props = unk44;
    if (props != 0 && !noRegeneration) {
        if (param_1 == 0) {
            int n = regenerationPropertyNonCombat;
            if (n > 0) {
                AddCurrent(props->GetTotal(n));
                return;
            }
        }
        else if (param_1 == 1) {
            int n = regenerationPropertyCombat;
            if (n > 0) {
                AddCurrent(props->GetTotal(n));
            }
        }
    }
}
