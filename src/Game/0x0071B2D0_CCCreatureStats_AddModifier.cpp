class CreatureProperties {
public:
    int pad0[9];   // 0x24 bytes
    float GetCurrent(unsigned int id);
    void AddModifier(unsigned int id, float value);
};

class CCCreatureStats {
public:
    char pad0[0x190];
    CreatureProperties properties;
    void NotifyPropertyChanged(int property, float oldValue, int flag);
    void AddModifier(unsigned int id, float value, int a3);
};

// FUNCTION: 0x0071B2D0
void CCCreatureStats::AddModifier(unsigned int id, float value, int a3)
{
    float old = properties.GetCurrent(id);
    properties.AddModifier(id, value);
    NotifyPropertyChanged(id, old, a3);
}
