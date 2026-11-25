// Candidate for 0x00A67860 AnimBaseVFX::LoadModel.

namespace Multithreading {
    unsigned int GetCurrentThreadId();
}

extern unsigned int g_graphicsThreadId;
extern unsigned char g_vfxModelLoadInProgress;

class AnimModelLods {
public:
    bool LoadModel(void* modelNames, void* async, unsigned int a, unsigned int b, unsigned int c, int d);
    bool LoadCrustModel(int a, int b, int c, int d, int e, void* crustTarget);
};

#include "AnimBase.h"


class AnimBaseVFX : public AnimBase {
public:
    bool LoadModel(void* modelName, unsigned int a2, unsigned int a3, int zero, void* crustTarget, bool useCrust);
    virtual ~AnimBaseVFX();  // override: slot 0 (+0x0)
};

// FUNCTION: 0x00A67860
bool AnimBaseVFX::LoadModel(void* modelName, unsigned int a2, unsigned int a3, int zero, void* crustTarget, bool useCrust)
{
    bool result = false;
    bool isGraphics = Multithreading::GetCurrentThreadId() == g_graphicsThreadId;
    if (isGraphics) {
        g_vfxModelLoadInProgress = 1;
    }
    if (useCrust == 1) {
        if (crustTarget != 0) {
            result = modelLods->LoadCrustModel((int)modelName, (int)modelName, a2, a3, zero, crustTarget);
        }
    } else {
        result = modelLods->LoadModel(modelName, modelName, a2, a3, zero, 0);
    }
    if (isGraphics) {
        g_vfxModelLoadInProgress = 0;
    }
    SetWeaponTrailsEnabled(true);
    return result;
}
