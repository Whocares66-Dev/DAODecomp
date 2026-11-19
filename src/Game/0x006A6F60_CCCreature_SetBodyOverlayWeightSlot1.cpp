class AnimWeightRequests {
public:
    void SetRequest(unsigned int slot, int mode, float weight, float blendTime);
};

class CAppearance {
public:
    char pad0[0x58];
    unsigned short appearanceType;  // 0x58
    bool IsType(int t) { bool r = appearanceType == t; return r; }
    bool IsType3() { return IsType(3); }
};

class CRules {
public:
    static float __cdecl GetGlobalFloat(unsigned int row, unsigned int columnHash, float defaultValue);
};

class CCCreature {
public:
    char pad0[0x154];
    int unk154;                     // 0x154
    char pad1[0x7B0 - 0x158];
    CAppearance* appearance;        // 0x7B0
    char pad2[0xB29 - 0x7B4];
    bool combatSpeed;               // 0xB29

    unsigned char GetGender();
    void SetBodyOverlayWeightSlot1(float blend);
};

// FUNCTION: 0x006A6F60
void CCCreature::SetBodyOverlayWeightSlot1(float blend)
{
    if (unk154 != 0)
    {
        float local = 0.0f;
        bool isT3 = false;
        if (!combatSpeed)
            isT3 = appearance->appearanceType == 3;
        if (isT3)
        {
            if (GetGender() == 1)
                local = CRules::GetGlobalFloat(0x14, 0x3fc13de1, 0.2f);
            else
                local = 0.1f;
        }
        ((AnimWeightRequests*)(unk154 + 0x208))->SetRequest(1, 1, local, -1.0f);
    }
}
