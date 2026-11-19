// Candidate for 0x006A5200 CCCreature::ThrottleUpdate.

class SEffectsHolder {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual int GetModelLodLevel();
};

class Stub {
public:
    int pad[4];
    unsigned char GetByte_0xC();
};

class CCCreature {
public:
    int pad0[0x70 / 4];      // 0x000 - 0x06F
    SEffectsHolder effects;  // 0x070
    int pad1[(0x4F8 - 0x74) / 4];
    Stub isInParty;          // 0x4F8
    int pad2[(0xCFC - 0x508) / 4];
    unsigned char modelOnScreen;  // 0xCFC
    char pad3[0xD00 - 0xCFD];
    float timeSinceFullUpdate;    // 0xD00

    void UpdateModelOnScreen();
    bool ThrottleUpdate(float* param_1);
};

// FUNCTION: 0x006A5200
bool CCCreature::ThrottleUpdate(float* param_1)
{
    UpdateModelOnScreen();
    if (timeSinceFullUpdate < 0.0f)
    {
        timeSinceFullUpdate = *param_1;
    }
    else
    {
        timeSinceFullUpdate = *param_1 + timeSinceFullUpdate;
        if (!modelOnScreen)
        {
            static unsigned char s_throttleUpdates;
            if (!isInParty.GetByte_0xC() && s_throttleUpdates)
            {
                float thr = 0.5f;
                int lod = effects.GetModelLodLevel();
                if (lod == 0)
                    thr = 0.1f;
                else if (lod == 2)
                    thr = 0.2f;
                if (timeSinceFullUpdate < thr)
                    return false;
            }
        }
    }
    *param_1 = timeSinceFullUpdate;
    timeSinceFullUpdate = 0.0f;
    return true;
}
