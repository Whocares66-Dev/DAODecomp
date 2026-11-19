class CreatureProperties {
public:
    float GetCurrent(int id);
    void AddCurrent(unsigned int id, float value);
};

class CCCreatureStats {
public:
    char pad0[0x190];
    CreatureProperties properties;
    void NotifyPropertyChanged(int property, float oldValue, int flag);
    void AddToCurrent(int property, float value, int flag);
};

// FUNCTION: 0x0071B370
void CCCreatureStats::AddToCurrent(int property, float value, int flag) {
    float oldValue = properties.GetCurrent(property);
    properties.AddCurrent(property, value);
    NotifyPropertyChanged(property, oldValue, flag);
}
