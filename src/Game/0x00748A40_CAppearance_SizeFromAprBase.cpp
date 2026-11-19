class CRules {
public:
    bool GetFloat(unsigned int table, unsigned int row, unsigned int column, float* out);
};

extern CRules* g_rules;

class CAppearance {
public:
    char pad0[0x50];
    unsigned char gender;                  // +0x50
    char pad1[0x58 - 0x51];
    unsigned short appearanceType;         // +0x58
    void SetRadius(float r);
    void SetHeight(float h);
    void SizeFromAprBase(unsigned short type);
};

// FUNCTION: 0x00748A40
void CAppearance::SizeFromAprBase(unsigned short type)
{
    appearanceType = type;
    float radius = 0.6f;
    float height = 1.8f;
    g_rules->GetFloat(2, type, 0xb04db298, &radius);
    if (gender == 2) {
        g_rules->GetFloat(2, appearanceType, 0x1b23d645, &height);
    } else {
        g_rules->GetFloat(2, appearanceType, 0xdd1f4c1, &height);
    }
    SetRadius(radius);
    SetHeight(height);
}
