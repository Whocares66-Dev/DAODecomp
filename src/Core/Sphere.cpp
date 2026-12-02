// The original translation unit of the object 0x004D4F40..0x004D50E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// From src/Rendering/0x00458EB0_SetGraphicsDetailLevel.cpp
// Candidate for 0x00458EB0 SetGraphicsDetailLevel.

// MSVC 8's intrinsic declarations conflict with the Windows SDK prototypes.
#define _interlockedbittestandset msvc8_interlockedbittestandset
#define _interlockedbittestandreset msvc8_interlockedbittestandreset
#include "Math/Sphere.h"
#include <intrin.h>
#include "Graphics/MaterialObjectManager.h"
#include "Graphics/MaterialManager.h" // verified class header (tools/adopt.py)
#include "Eclipse/IGraphicsInternal.h"
#include "CClientExoApp.h"
#include "Math/Vector4f.h"
#include <xmmintrin.h>
#include "Math/Matrix4x4f.h"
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

// From src/Core/0x004D4F40_Math_Sphere_Sphere.cpp
// FUNCTION: 0x004D4F40
Math::Sphere::Sphere() : center(0.0f, 0.0f, 0.0f)
{
    radius = 1.0f;
    Math::Vector4f t(0.0f, 0.0f, 0.0f);
    _mm_store_ps(&center.x, _mm_load_ps(&t.x));
}

#define centerX this->center.x
#define centerY this->center.y
#define centerZ this->center.z

// From src/Core/0x004D4F80_Math_Sphere_SetCenterRadius.cpp
// FUNCTION: 0x004D4F80
void Math::Sphere::SetCenterRadius(const void *centerRadius)
{
    const float *p = (const float *)centerRadius;
    centerX = p[0];
    centerY = p[1];
    centerZ = p[2];
    radius = p[3];
}

// From src/Core/0x004D4FA0_Math_Sphere_Set.cpp
// FUNCTION: 0x004D4FA0
void Math::Sphere::Set(const __m128 *c, const float *r)
{
    radius = *r;
    _mm_store_ps(&center.x, *c);
}

// From src/Core/0x004D4FC0_Math_Sphere_operator.cpp
// FUNCTION: 0x004D4FC0
Math::Sphere &Math::Sphere::operator=(const Sphere &other)
{
    if (&other != this)
    {
        radius = other.radius;
        _mm_store_ps(&center.x, _mm_load_ps(&other.center.x));
    }
    return *this;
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

// From src/Rendering/0x0053DF30_RandomSignedUnitFloat.cpp
// Candidate for 0x0053DF30 RandomSignedUnitFloat.

extern unsigned int g_randomState; // 0x00C31994

namespace GraphicsStructures
{
extern unsigned int ClothWindRandomSeed;

}

#include "Graphics/IRenderableNode.h"
#include "GraphicsStructures/ObjectNode.h" // verified class header (tools/adopt.py)

namespace GraphicsStructures
{
void __cdecl AddNodeTreeRenderFlags(ObjectNode *node, unsigned int flags);
}
