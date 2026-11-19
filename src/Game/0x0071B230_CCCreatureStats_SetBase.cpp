class CreatureProperties {
public:
    char pad0[0x24];
    float GetCurrent(unsigned int id);
    void SetBase(unsigned int id, float value);
};

class CCCreatureStats {
public:
    char pad0[0x190];
    CreatureProperties properties;
    void NotifyPropertyChanged(unsigned int property, float oldValue, int flag);
    void SetBase(unsigned int id, float value, int flag);
};

// FUNCTION: 0x0071B230
void CCCreatureStats::SetBase(unsigned int id, float value, int flag)
{
    float old = properties.GetCurrent(id);
    properties.SetBase(id, value);
    NotifyPropertyChanged(id, old, flag);
}
