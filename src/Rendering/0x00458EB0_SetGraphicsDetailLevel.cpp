// Candidate for 0x00458EB0 SetGraphicsDetailLevel.

// MSVC 8's intrinsic declarations conflict with the Windows SDK prototypes.
#define _interlockedbittestandset msvc8_interlockedbittestandset
#define _interlockedbittestandreset msvc8_interlockedbittestandreset
#include <intrin.h>
#undef _interlockedbittestandreset
#undef _interlockedbittestandset
#include "Graphics/MaterialManager.h"  // verified class header (tools/adopt.py)
// Isolate helper declarations duplicated by the independently verified headers.
#define IMemoryFootprint MaterialObjectManagerMemoryFootprint
#define Mutex MaterialObjectManagerMutex
#define ScopedLock MaterialObjectManagerScopedLock
#define wstring MaterialObjectManagerWString
#define SynchSafePointer MaterialObjectManagerSynchSafePointer
#include "Graphics/MaterialObjectManager.h"  // verified class header (tools/adopt.py)
#undef SynchSafePointer
#undef wstring
#undef ScopedLock
#undef Mutex
#undef IMemoryFootprint
namespace Renderer {
namespace ShadowMaps {
void __cdecl SetEnabled(unsigned char enabled);
void SetDetailLevel(int level);
}
void* __cdecl GetViewState();
}

namespace Eclipse {
class IGraphicsInternal {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void ApplyLightQuality();
    void WaitForRenderThread();
};
}

class CClientExoApp {
public:
    void RemakeTreeBounds();
};

extern Eclipse::IGraphicsInternal* g_graphics;
extern bool g_lowEndHardwareMode;
extern int g_graphicsDetailLevel;
extern float g_emitterLodDistance0;
extern float g_emitterLodDistance1;
extern float g_emitterLodDistance2;
extern float g_treeLodFactor;
extern float g_creatureShowDistance;
extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x00458EB0
void SetGraphicsDetailLevel(int level)
{
    g_graphics->WaitForRenderThread();
    if (g_lowEndHardwareMode)
        level = 0;
    g_graphicsDetailLevel = level;
    float uVar1;
    switch (level) {
    case 0:
        g_emitterLodDistance0 = 100.0f;
        g_emitterLodDistance1 = 25.0f;
        g_emitterLodDistance2 = 5.0f;
        Renderer::ShadowMaps::SetEnabled(0);
        g_treeLodFactor = 0.5f;
        uVar1 = 30.0f;
        break;
    case 1:
        g_emitterLodDistance0 = 1000.0f;
        g_emitterLodDistance1 = 40.0f;
        g_emitterLodDistance2 = 15.0f;
        Renderer::ShadowMaps::SetEnabled(1);
        g_treeLodFactor = 1.0f;
        uVar1 = 35.0f;
        break;
    case 3:
        g_emitterLodDistance0 = 1000.0f;
        g_emitterLodDistance1 = 80.0f;
        g_emitterLodDistance2 = 30.0f;
        Renderer::ShadowMaps::SetEnabled(1);
        g_treeLodFactor = 1.5f;
        uVar1 = 60.0f;
        break;
    default:
        g_emitterLodDistance0 = 1000.0f;
        g_emitterLodDistance1 = 60.0f;
        g_emitterLodDistance2 = 30.0f;
        Renderer::ShadowMaps::SetEnabled(1);
        g_treeLodFactor = 1.2f;
        uVar1 = 50.0f;
        break;
    }
    Graphics::MaterialManager::Get()->RebindMaterials();
    Graphics::MaterialObjectManager::Get()->ReloadAll();
    if (g_graphics)
        g_graphics->ApplyLightQuality();
    Renderer::ShadowMaps::SetDetailLevel(level);
    float s = 0.0f;
    if (g_graphicsDetailLevel == 0)
        s = 0.2f;
    float* vs = (float*)((char*)Renderer::GetViewState() + 0xc0);
    vs[0] = s;
    vs[1] = s;
    vs[2] = s;
    vs[3] = 1.0f;
    g_creatureShowDistance = uVar1;
    if (g_clientExoApp)
        g_clientExoApp->RemakeTreeBounds();
}
