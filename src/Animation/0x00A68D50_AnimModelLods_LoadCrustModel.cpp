#include "AnimModelLods.h"
#include "Graphics.h"  // verified class header (tools/adopt.py)
#include "Eclipse/IGraphicsInternal.h"
extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x00A68D50
bool AnimModelLods::LoadCrustModel(int a, int b, int c, int d, int e, void* crustTarget)
{
    ReleaseCurrentLod();
    pendingModel = (Graphics::IBaseObject*)g_graphics->CreateModelNodeFromFile((void*)a, (void*)b, crustTarget, c, d, e);
    ActivatePendingModel(0, owner->ownerLodLevel);
    return true;
}
