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
    int pad0[0x14];
    float modifier;
    float modifierAsCleared;
    float current;
};

// FUNCTION: 0x0079C8B0
void CreaturePropertyDepletable::AddModifier(float value)
{
    modifier = modifier + value;
    SetCurrent(current);
}
