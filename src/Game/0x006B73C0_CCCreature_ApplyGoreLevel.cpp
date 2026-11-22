// Candidate for 0x006B73C0 CCCreature::ApplyGoreLevel.

#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
class ScriptBackend;

class CAppearance {
public:
    float ForScript_GetCreatureGoreLevel();
};

bool SetModelGoreThreshold(void* model, float goreLevel);

class CCCreature {
public:
    int pad0[0x70 / 4];      // 0x000 - 0x06F
    int effects[sizeof(SEffectsHolder) / sizeof(int)];  // 0x070, abstract effects subobject storage
    bool ApplyGoreLevel(ScriptBackend* backend);
};

// FUNCTION: 0x006B73C0
bool CCCreature::ApplyGoreLevel(ScriptBackend* backend)
{
    void* model = reinterpret_cast<void*>(reinterpret_cast<SEffectsHolder*>(effects)->GetAnimation());
    if (model != 0)
    {
        float level = ((CAppearance*)backend)->ForScript_GetCreatureGoreLevel();
        return SetModelGoreThreshold(model, level);
    }
    return true;
}
