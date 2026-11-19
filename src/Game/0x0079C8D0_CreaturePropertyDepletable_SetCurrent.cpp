namespace Math {
float __cdecl Clamp(float value, float maximum, float minimum);
}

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
    int pad0[(0x44 - 4) / 4];
    int unk44;
    int pad1[(0x54 - 0x48) / 4];
    float modifier;
    float modifierAsCleared;
    float current;
    int pad2[(0x78 - 0x60) / 4];
    float minimumCurrent;
};

// FUNCTION: 0x0079C8D0
void CreaturePropertyDepletable::SetCurrent(float value)
{
    current = Math::Clamp(value, GetTotal(), minimumCurrent);
    if (unk44 != 0) {
        *(char*)(unk44 + 0x20) = 1;
    }
}
