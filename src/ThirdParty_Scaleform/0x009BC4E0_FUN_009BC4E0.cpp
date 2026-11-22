// Candidate for 0x0046C4F0 Graphics::ISceneSubManager::ISceneSubManager. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Graphics/ISceneSubManager.h"  // verified class header (tools/adopt.py)
// This Scaleform constructor uses its original dispatch table, whose concrete
// entries differ from the abstract Graphics interface.
extern void* const DAT_00B5263C[];

// FUNCTION: 0x009BC4E0
Graphics::ISceneSubManager::ISceneSubManager(int type, void* scene)
{
    *reinterpret_cast<void* const**>(this) = DAT_00B5263C;
    ISceneSubManager_data.kind = type;
    ISceneSubManager_data.scene = (ISceneInstance*)scene;
}

