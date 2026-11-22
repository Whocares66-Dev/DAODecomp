// Candidate for 0x006A5200 CCCreature::ThrottleUpdate.

#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
namespace SmartData { class Attribute {
public:
    int pad[4];
    unsigned char GetByte_0xC();
};
}

class CCCreature {
public:
    int pad0[0x70 / 4];      // 0x000 - 0x06F
    int effects[sizeof(SEffectsHolder) / sizeof(int)];  // abstract subobject at 0x070
    int pad1[(0x4F8 - 0x70 - sizeof(SEffectsHolder)) / 4];
    SmartData::Attribute isInParty;          // 0x4F8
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
                int lod = reinterpret_cast<SEffectsHolder*>(effects)->GetModelLodLevel();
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
