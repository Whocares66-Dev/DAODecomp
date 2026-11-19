class CreatureProperties {
public:
    float GetCurrent(unsigned int id);
    void SetModifier(unsigned int id, float value);
};

class CCCreatureStats {
public:
    char pad0[0x190];
    CreatureProperties properties;
    void NotifyPropertyChanged(int property, float oldValue, int flag);
    void SetModifier(unsigned int id, float value, int flag);
};

// FUNCTION: 0x0071B280
void CCCreatureStats::SetModifier(unsigned int id, float value, int flag)
{
    float old = properties.GetCurrent(id);
    properties.SetModifier(id, value);
    NotifyPropertyChanged(id, old, flag);
}
