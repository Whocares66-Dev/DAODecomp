// The original translation unit of the object 0x004D4F40..0x004D50E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// From src/Rendering/0x00458EB0_SetGraphicsDetailLevel.cpp
// Candidate for 0x00458EB0 SetGraphicsDetailLevel.

// MSVC 8's intrinsic declarations conflict with the Windows SDK prototypes.
#include "PCH/CorePCH.h"

#define _interlockedbittestandset msvc8_interlockedbittestandset
#define _interlockedbittestandreset msvc8_interlockedbittestandreset
#include "Math/Sphere.h"
#include <intrin.h>
#include "Graphics/MaterialObjectManager.h"
#include "Graphics/MaterialManager.h"
#include "Eclipse/IGraphicsInternal.h"
#include "CClientExoApp.h"
#include "Math/Vector4f.h"
#include <xmmintrin.h>
#include "Math/Matrix4x4f.h"
#include "Graphics/IRenderableNode.h"
#include "GraphicsStructures/ObjectNode.h"
#undef _interlockedbittestandreset
#undef _interlockedbittestandset

namespace Renderer
{
namespace ShadowMaps
{
void __cdecl SetEnabled(unsigned char enabled);

void SetDetailLevel(int level);

} // namespace ShadowMaps

class RenderContext;
RenderContext *__cdecl GetViewState();

} // namespace Renderer

extern Eclipse::IGraphicsInternal *g_graphics;

extern bool g_lowEndHardwareMode;

extern int g_graphicsDetailLevel;

extern float g_emitterLodDistance0[3];

extern float g_treeLodFactor;

extern float g_creatureShowDistance;

#include "Gff4/ImageView.h"
#include "Gff4/TemplateView.h"

// From src/Core/0x004D4F40_Math_Sphere_Sphere.cpp
// FUNCTION: 0x004D4F40
inline __declspec(noinline) Math::Sphere::Sphere() : center(0.0f, 0.0f, 0.0f)
{
    radius = 1.0f;
    Math::Vector4f t(0.0f, 0.0f, 0.0f);
    _mm_store_ps(&center.x, _mm_load_ps(&t.x));
}

void dao_emit_Sphere_ctor(Math::Sphere *p)
{
    p->Math::Sphere::Sphere();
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
inline __declspec(noinline) void Math::Sphere::Set(const __m128 *c, const float *r)
{
    radius = *r;
    _mm_store_ps(&center.x, *c);
}

extern __declspec(selectany) void (Math::Sphere::*const g_emit_Sphere_Set)(const __m128 *,
                                                                           const float *) = &Math::Sphere::Set;

// From src/Core/0x004D4FC0_Math_Sphere_operator.cpp
// FUNCTION: 0x004D4FC0
inline __declspec(noinline) Math::Sphere &Math::Sphere::operator=(const Sphere &other)
{
    if (&other != this)
    {
        radius = other.radius;
        _mm_store_ps(&center.x, _mm_load_ps(&other.center.x));
    }
    return *this;
}

extern __declspec(selectany) Math::Sphere &(Math::Sphere::*const g_emit_Sphere_assign)(const Math::Sphere &) =
    &Math::Sphere::operator=;

// From src/Rendering/0x004D4FF0_TransformPositionInPlace.cpp

namespace Homogeneous
{
using Math::Vector4f;

}

// The sphere's center through a 4x4 matrix, in place.
// FUNCTION: 0x004D4FF0
void Math::Sphere::TransformPositionInPlace(float *matrix)
{
    Homogeneous::Vector4f v;
    v.x = center.x;
    v.y = center.y;
    v.z = center.z;
    v.w = 1.0f;
    Homogeneous::Vector4f out;
    float *r = Math::Matrix4x4f::MultiplyVector4(&out.x, matrix, &v.x);
    Homogeneous::Vector4f res;
    res.x = r[0];
    res.y = r[1];
    res.z = r[2];
    res.w = r[3];
    res.NormalizeW();
    *(__m128 *)&center = *(__m128 *)&res;
}

// From src/Rendering/0x0053DF30_RandomSignedUnitFloat.cpp
// Candidate for 0x0053DF30 RandomSignedUnitFloat.

extern unsigned int g_randomState; // 0x00C31994

namespace GraphicsStructures
{
extern unsigned int ClothWindRandomSeed;

void __cdecl AddNodeTreeRenderFlags(ObjectNode *node, unsigned int flags);

} // namespace GraphicsStructures

// FUNCTION: 0x004D5070
Gff4::TemplateView *Gff4::TemplateView::Init(unsigned int base, unsigned int size, unsigned int recordAddress,
                                             unsigned int fieldsAddress)
{
    imageBase = base;
    imageSize = size;
    record = reinterpret_cast<TemplateRecord *>(recordAddress);
    fields = reinterpret_cast<void *>(fieldsAddress);
    if (base && size && recordAddress && fieldsAddress)
    {
        unsigned int end = size + base;
        if (recordAddress <= end && recordAddress > base && fieldsAddress <= end && fieldsAddress > base)
            return this;
    }
    imageBase = 0;
    imageSize = 0;
    record = 0;
    fields = 0;
    return this;
}
