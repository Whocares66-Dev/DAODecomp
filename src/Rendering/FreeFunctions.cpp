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
bool g_lowEndHardwareMode;
int g_graphicsDetailLevel = 2;
float g_emitterLodDistance0[3] = {2000.0f, 80.0f, 30.0f};
float g_treeLodFactor = 1.0f;
float g_creatureShowDistance = 60.0f;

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

// From src/Rendering/0x0053AD20_MaskedFlagsDiffer.cpp
// Candidate for 0x0053AD20 MaskedFlagsDiffer. Check: python tools/daocheck.py
// <this file> Put the declarations it needs above (classes, callees, globals),
// then the function.

// From src/Rendering/0x0053DF30_RandomSignedUnitFloat.cpp
// Candidate for 0x0053DF30 RandomSignedUnitFloat.

extern unsigned int g_randomState; // 0x00C31994

// From src/Rendering/0x00586770_RandomFloatInRange.cpp
namespace GraphicsStructures
{
unsigned int ClothWindRandomSeed;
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
