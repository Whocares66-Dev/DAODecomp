class CreatureProperties {
public:
    int unk0[9];
    float GetCurrent(unsigned int id);
    void SetCurrent(unsigned int id, float value);
};

class CCCreatureStats {
public:
    char pad0[0x190];
    CreatureProperties properties;
    void NotifyPropertyChanged(int property, float oldValue, int flag);
    void SetCurrent(unsigned int id, float value, int flag);
};

// FUNCTION: 0x0071B320
void CCCreatureStats::SetCurrent(unsigned int id, float value, int flag) {
    float old = properties.GetCurrent(id);
    properties.SetCurrent(id, value);
    NotifyPropertyChanged(id, old, flag);
}
