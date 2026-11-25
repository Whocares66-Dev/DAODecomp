#include "Graphics.h"  // verified class header (tools/adopt.py)
#include "Eclipse/IGraphicsInternal.h"
extern Eclipse::IGraphicsInternal* g_graphics;

struct LodOwner {
    char pad[0x150];
    int level;
};

class AnimModelLods {
public:
    LodOwner* owner;
    char pad0[0x4];
    void* pendingModel;
    void ReleaseCurrentLod();
    bool ActivatePendingModel(int mode, int level);
    bool LoadCrustModel(int a, int b, int c, int d, int e, void* crustTarget);
};

// FUNCTION: 0x00A68D50
bool AnimModelLods::LoadCrustModel(int a, int b, int c, int d, int e, void* crustTarget)
{
    ReleaseCurrentLod();
    pendingModel = g_graphics->CreateModelNode((void*)a, (void*)b, crustTarget, c, d, e);
    ActivatePendingModel(0, owner->level);
    return true;
}
