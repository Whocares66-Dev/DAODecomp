#include <intrin.h>
#include "Graphics/MaterialObjectManager.h"
#include "Graphics/MaterialManager.h" // verified class header (tools/adopt.py)
#include "Eclipse/IGraphicsInternal.h"
#include "CClientExoApp.h"
#include "Math/Vector4f.h"
#include <xmmintrin.h>
#include "Math/Matrix4x4f.h"

// From src/Rendering/0x00458EB0_SetGraphicsDetailLevel.cpp
// Candidate for 0x00458EB0 SetGraphicsDetailLevel.

// MSVC 8's intrinsic declarations conflict with the Windows SDK prototypes.
#define _interlockedbittestandset msvc8_interlockedbittestandset
#define _interlockedbittestandreset msvc8_interlockedbittestandreset
#undef _interlockedbittestandreset
#undef _interlockedbittestandset

namespace Renderer
{
namespace ShadowMaps
{
void __cdecl SetEnabled(unsigned char enabled);
void SetDetailLevel(int level);
} // namespace ShadowMaps
void *__cdecl GetViewState();
} // namespace Renderer

extern Eclipse::IGraphicsInternal *g_graphics;
extern bool g_lowEndHardwareMode;
extern int g_graphicsDetailLevel;
extern float g_emitterLodDistance0;
extern float g_emitterLodDistance1;
extern float g_emitterLodDistance2;
extern float g_treeLodFactor;
extern float g_creatureShowDistance;

// FUNCTION: 0x00458EB0
void SetGraphicsDetailLevel(int level)
{
    g_graphics->WaitForRenderThread();
    if (g_lowEndHardwareMode)
        level = 0;
    g_graphicsDetailLevel = level;
    float uVar1;
    switch (level)
    {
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
    float *vs = (float *)((char *)Renderer::GetViewState() + 0xc0);
    vs[0] = s;
    vs[1] = s;
    vs[2] = s;
    vs[3] = 1.0f;
    g_creatureShowDistance = uVar1;
    if (g_clientExoApp)
        g_clientExoApp->RemakeTreeBounds();
}

// From src/Rendering/0x004D4FF0_TransformPositionInPlace.cpp
// Candidate for 0x004D4FF0 TransformPositionInPlace.

namespace Homogeneous
{
using Math::Vector4f;
}

class PositionedEntity
{
  public:
    char pad0[0x10];
    __declspec(align(16)) Math::Vector4f position;
    void TransformPositionInPlace(float *matrix);
};

// FUNCTION: 0x004D4FF0
void PositionedEntity::TransformPositionInPlace(float *matrix)
{
    Homogeneous::Vector4f v;
    v.x = position.x;
    v.y = position.y;
    v.z = position.z;
    v.w = 1.0f;
    Homogeneous::Vector4f out;
    float *r = ((float *(__cdecl *)(float *, float *, float *))Math::Matrix4x4f::MultiplyVector4)((float *)&out, matrix,
                                                                                                  (float *)&v);
    Homogeneous::Vector4f res;
    res.x = r[0];
    res.y = r[1];
    res.z = r[2];
    res.w = r[3];
    res.NormalizeW();
    *(__m128 *)&position = *(__m128 *)&res;
}

// From src/Rendering/0x0053AD20_MaskedFlagsDiffer.cpp
// Candidate for 0x0053AD20 MaskedFlagsDiffer. Check: python tools/daocheck.py
// <this file> Put the declarations it needs above (classes, callees, globals),
// then the function.

// FUNCTION: 0x0053AD20
bool __cdecl MaskedFlagsDiffer(unsigned int mask, unsigned int a, unsigned int b)
{
    return (mask & a) != (mask & b);
}

// From src/Rendering/0x0053DF30_RandomSignedUnitFloat.cpp
// Candidate for 0x0053DF30 RandomSignedUnitFloat.

extern unsigned int g_randomState; // 0x00C31994

// FUNCTION: 0x0053DF30
float __cdecl RandomSignedUnitFloat(void)
{
    g_randomState = g_randomState * 0x343fd + 0x269ec3;
    return (float)(int)((g_randomState >> 0x10) & 0x7fff) * 6.103701889514923e-05 - 1.0;
}

// From src/Rendering/0x00586770_RandomFloatInRange.cpp
namespace GraphicsStructures
{
extern unsigned int ClothWindRandomSeed;
}

// FUNCTION: 0x00586770
float __stdcall RandomFloatInRange(float lo, float hi)
{
    GraphicsStructures::ClothWindRandomSeed = GraphicsStructures::ClothWindRandomSeed * 0x343fd + 0x269ec3;
    unsigned int r = (GraphicsStructures::ClothWindRandomSeed >> 0x10) & 0x7fff;
    float f = (float)(int)r * 3.0518509447574615e-05;
    return (hi - lo) * f + lo;
}

#include "Graphics/IRenderableNode.h"
#include "GraphicsStructures/ObjectNode.h" // verified class header (tools/adopt.py)
namespace Graphics
{
}

namespace GraphicsStructures
{
void __cdecl AddNodeTreeRenderFlags(ObjectNode *node, unsigned int flags);
}

namespace GraphicsStructures
{
// From src/Rendering/0x00555FC0_GraphicsStructures_AddNodeTreeRenderFlags.cpp
// FUNCTION: 0x00555FC0
void __cdecl AddNodeTreeRenderFlags(ObjectNode *node, unsigned int flags)
{
    if (node != 0)
    {
        Graphics::IRenderableNode *r =
            (*reinterpret_cast<Graphics::IRenderableNode *(__thiscall ***)(Graphics::IAnimatableNode *)>(node))[11](
                node);
        if (r != 0)
        {
            unsigned int old = r->flags;
            r->flags = old | flags;
            if ((old | flags) != old)
                r->SyncUmbraProperties(old);
        }
        for (unsigned int i = 0; i < node->children.size(); ++i)
        {
            AddNodeTreeRenderFlags(node->children[i], flags);
        }
    }
}
} // namespace GraphicsStructures
