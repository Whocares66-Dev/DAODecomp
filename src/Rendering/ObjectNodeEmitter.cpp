// The original translation unit of the object 0x0053DAB0..0x0053E280 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32
#define WIN32
#endif
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
// From src/Rendering/0x00458EB0_SetGraphicsDetailLevel.cpp
// Candidate for 0x00458EB0 SetGraphicsDetailLevel.

// MSVC 8's intrinsic declarations conflict with the Windows SDK prototypes.
#define _interlockedbittestandset msvc8_interlockedbittestandset
#define _interlockedbittestandreset msvc8_interlockedbittestandreset
#include "GraphicsStructures/EmitterFlipbook.h"
#include "GraphicsStructures/EmitterUpdateTask.h"
#include <windows.h>
#include "dao_x87.h"
#include "Graphics/Batch.h"
#include "GraphicsStructures/AgeMapKey.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/SplatObject.h"
#include "GraphicsStructures/SplatObjectVertexPool.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/ParticleVertexPool.h"
#include "Graphics/MaterialObjectInstance.h"
#include "StringMap.h"
#include "ECBase/ECString.h"
#include "Math/Float4.h"
#include "Math/VectorUA4f.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/Dependency.h"
#include "GraphicsStructures/EmitterRenderData.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Physics/PhysicsActor.h"
#include "GraphicsStructures/SpriteParticle.h"
#include "Physics/IPhysicsScene.h"
#include "Graphics/ISceneInstance.h"
#include "Math/CollisionOutputParameter.h"
#include "Math/Vector3.h"
#include "Math/Vector3f.h"
#include <math.h>
#include <NxPhysics.h>

// 0x0046C760, instantiated in Object.cpp.
extern template __declspec(nothrow) void std::vector<GraphicsStructures::EmitterAttachmentShape>::_Tidy();

namespace Physics
{
unsigned char __cdecl GetShapeAllowEmitterSpawn(NxShape *shape);

float __cdecl GetShapeVolume(NxShape *shape);

} // namespace Physics

namespace Math
{
float __cdecl FastSqrt(float x);

}

extern const double DAT_00ADE210;

float __cdecl RandomUnitFloat();

float __cdecl RandomSignedUnitFloat();

extern unsigned int g_randomState;

extern Eclipse::IGraphicsInternal *g_graphics;

template <> std::vector<GraphicsStructures::Dependency *>::vector(size_type);

template <> __declspec(nothrow) void std::vector<GraphicsStructures::Dependency *>::_Tidy();

typedef StringMap<Math::VectorUA4f, ECBase::ECString> UserParamMap;

namespace GraphicsStructures
{
__forceinline bool IsExpired(const Splat &splat)
{
    if (splat.age < 0.0f)
        return true;
    return splat.inverseLife * splat.age >= 1.0;
}

} // namespace GraphicsStructures

// Preserve the executable's out-of-line library calls.
inline Math::Sphere::~Sphere()
{
}

inline Math::CollisionObject::~CollisionObject()
{
}

#include "Math/Vector4f.h"
#include <xmmintrin.h>
#include "ECMemory/ECMemory.h"
#include "ECMemory/Pools.h"
#include <new>
#include <intrin.h>
#include "Graphics/MaterialObjectManager.h"
#include "Graphics/MaterialManager.h" // verified class header (tools/adopt.py)
#include "CClientExoApp.h"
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

extern bool g_lowEndHardwareMode;

extern int g_graphicsDetailLevel;

extern float g_emitterLodDistance0;

extern float g_emitterLodDistance1;

extern float g_emitterLodDistance2;

extern float g_treeLodFactor;

extern float g_creatureShowDistance;

#include <ostream>

template <> std::wostream &std::operator<<(std::wostream &, const wchar_t *);

template <> std::wostream &std::wostream::operator<<(float);

static __forceinline float Len2(Vector3 v)
{
    return v.y * v.y + v.x * v.x + v.z * v.z;
}

__forceinline void Multiply(volatile float &out, const volatile float &a, float b)
{
    out = a * b;
}

// From
// src/Rendering/0x0053DAB0_GraphicsStructures_EmitterFlipbook_EmitterFlipbook.cpp
// FUNCTION: 0x0053DAB0
GraphicsStructures::EmitterFlipbook::EmitterFlipbook()
{
    unk4 = 0.0f;
    flag0 = 0;
    flag1 = 1;
    flag2 = 1;
    flag3 = 0;
    flag8 = 0;
}

// FUNCTION: 0x0053DAD0
void *GraphicsStructures::ObjectNodeEmitter::GetExportValue(int tag, unsigned char *isObjectLevel)
{
    if (isObjectLevel != 0)
    {
        *isObjectLevel = 0;
    }
    switch (tag)
    {
    case 6:
        return &this->params.life;
    case 7:
        return &this->params.lifeRange;
    case 8:
        return &this->params.birthrate;
    case 9:
        return &this->params.birthrateRange;
    case 10:
        return &this->params.initialSpeed;
    case 11:
        return &this->params.initialSpeedRange;
    case 12:
        return &this->params.acceleration;
    case 13:
        return &this->params.gravityMultiplier;
    case 14:
        return &this->params.initialRotationSpeed;
    case 15:
        return &this->params.initialRotationSpeedRange;
    case 0x1f:
        return &this->params.rotationalAcceleration;
    case 16:
        return &this->params.spawnSpreadX;
    case 17:
        return &this->params.spawnSpreadY;
    case 18:
        return &this->params.movementSpreadX;
    case 19:
        return &this->params.movementSpreadY;
    case 20:
        return &this->params.invMovementSpreadUpdateDelay;
    case 21:
        return &this->params.scaleRange;
    case 22:
        return &this->params.targetAttraction;
    case 23:
        return &this->params.targetRadius;
    case 0x1c:
        return &this->params.ageMapColorMultiplier[0];
    case 0x1d:
        return &this->params.ageMapScaleXMultiplier;
    case 0x1e:
        return &this->params.ageMapScaleYMultiplier;
    case 0x20:
        return &this->params.worldAxisAcceleration.v;
    case 0x25:
        if (this->splatObject != 0)
        {
            return &this->splatObject->colourMultiplier[0];
        }
        return 0;
    default:
        return ObjectNode::GetExportValue(tag, isObjectLevel);
    }
}

// FUNCTION: 0x0053DC80
void GraphicsStructures::ObjectNodeEmitter::LockSplatBuffer()
{
    return splatObject->vertexPool->Lock();
}

// FUNCTION: 0x0053DC90
bool GraphicsStructures::ObjectNodeEmitter::UnlockSplatBuffer()
{
    return splatObject->vertexPool->Unlock();
}

// FUNCTION: 0x0053DCB0
void GraphicsStructures::ObjectNodeEmitter::FadeOut()
{
    if (distanceFade > 0.0f)
    {
        distanceFadeDirection = -1.0f;
    }
}

// FUNCTION: 0x0053DCD0
void GraphicsStructures::ObjectNodeEmitter::FadeIn()
{
    if (distanceFade < 1.0f)
    {
        distanceFadeDirection = 1.0f;
    }
}

inline Math::CollisionOutputParameter::~CollisionOutputParameter()
{
}

namespace GraphicsStructures
{
template <> Array<Vector3>::~Array() throw();

template <> Array<Vector3f>::~Array() throw();

template <class T> T &Array<T>::operator[](unsigned int index)
{
    return data[index];
}

} // namespace GraphicsStructures

extern unsigned int g_randomState;

namespace
{
__forceinline int Random15()
{
    g_randomState = g_randomState * 0x343fd + 0x269ec3;
    return (g_randomState >> 16) & 0x7fff;
}

__forceinline Vector3f Add(const Vector3f &a, const Vector3f &b)
{
    return Vector3f(_mm_add_ps(a.simd, b.simd));
}

__forceinline Vector3f Negated(const Vector3f &a)
{
    float x = -a.x;
    float y = -a.y;
    float z = -a.z;
    return Vector3f(x, y, z);
}

__forceinline Vector3f Scaled(const Vector3f &axis, float factor)
{
    return Vector3f(axis.x * factor, axis.y * factor, axis.z * factor);
}

// The ray end points are unnamed temporaries (they share stack slots with
// columnOrigin and the scaled column step, as in the original frame). The
// volatile store keeps z, and with it y, in a float temporary until x has been
// written, which is the order the original stores them in.
__forceinline Vector3f RayPoint(const Vector3f &p, double dz)
{
    float y = p.y;
    float z;
    // HACK(0x005405E0): volatile store restores the original y/z float staging (see the comment above)
    const_cast<volatile float &>(z) = (float)(p.z + dz);
    return Vector3f(p.x, y, z);
}

__forceinline Vector3 &CopyVector3(Vector3 &dst, const Vector3 &src)
{
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
    return dst;
}

__forceinline void IncludeHeight(float &maximum, float &difference, const Vector3 &center, const Vector3 &neighbor)
{
    difference = (float)fabs(neighbor.z - center.z);
    if (!(maximum > difference))
        maximum = difference;
}

} // namespace

static __forceinline float SplatPercentLifeElapsed(const GraphicsStructures::Splat &particle)
{
    double fraction;
    if (particle.inverseLife == -1.0f)
        return 0.0f;
    if (particle.age < 0.0f)
        goto expired;

    fraction = static_cast<const volatile float &>(particle.age) * particle.inverseLife;
    if (fraction >= 1.0f)
        goto expired;
    return static_cast<float>(fraction);

expired:
    return 1.0f;
}

static __forceinline unsigned PackSplatColor(const Math::PointUA4f &color)
{
    unsigned alpha = DAO_FloatToInt(color.w);
    unsigned red = DAO_FloatToInt(color.x);
    unsigned green = DAO_FloatToInt(color.y);
    unsigned blue = DAO_FloatToInt(color.z);
    return (((((alpha << 8) | (red & 255)) << 8) | (green & 255)) << 8) | (blue & 255);
}

// From src/Core/0x0053DD30_Math_Vector4f_UnitZW.cpp
// FUNCTION: 0x0053DD30
const Math::Vector4f *__cdecl Math::Vector4f::UnitZW()
{
    static Math::Vector4f s_vector(0.0f, 0.0f, 1.0f, 0.0f);
    return &s_vector;
}

// From src/Core/0x0053DD70_Math_Vector4f_Saturate.cpp
// FUNCTION: 0x0053DD70
void Math::Vector4f::Saturate()
{
    x = MAX(0.0f, MIN(1.0f, x));
    y = MAX(0.0f, MIN(1.0f, y));
    z = MAX(0.0f, MIN(1.0f, z));
    w = MAX(0.0f, MIN(1.0f, w));
}

// From src/Core/0x0053DEC0_Math_Vector4f_Scaled.cpp
// FUNCTION: 0x0053DEC0
Math::Float4 Math::Vector4f::Scaled(float s) const
{
    Float4 out;
    out.x = s * x;
    out.y = y * s;
    out.z = z * s;
    out.w = s * w;
    return out;
}

// From src/Core/0x004C0350_WideEqualNoCase.cpp
// Candidate for 0x004C0350 WideEqualNoCase.

// From src/Core/0x004CA9A0_Crc32Wide.cpp
extern unsigned int g_crc32Table[256];

// FUNCTION: 0x0053DEF0
float RandomUnitFloat(void)
{
    g_randomState = g_randomState * 0x343fd + 0x269ec3;
    return (float)(int)((g_randomState >> 0x10) & 0x7fff) * 3.0518509447574615e-05;
}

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

// FUNCTION: 0x0053DF30
float __cdecl RandomSignedUnitFloat(void)
{
    g_randomState = g_randomState * 0x343fd + 0x269ec3;
    return (float)(int)((g_randomState >> 0x10) & 0x7fff) * 6.103701889514923e-05 - 1.0;
}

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

// FUNCTION: 0x0053DF70
unsigned int RandomBelow(unsigned int param_1)
{
    g_randomState = g_randomState * 0x343fd + 0x269ec3;
    return ((g_randomState >> 0x10) & 0x7fff) % param_1;
}

#include "ClampedUnitFloat.h"
// From src/Core/0x0070A9B0_Rect_ContainsPointWithMargin.cpp
#include "Rect.h"

// From src/Core/0x0053DFA0_Vector3_RotateAboutAxis.cpp
// FUNCTION: 0x0053DFA0
Vector3 *Vector3::RotateAboutAxis(Vector3 *__restrict out, const Vector3 *v, const Vector3 *axis, float angle)
{
    float c;
    float s;
    DAO_SinCos(angle, &s, &c);
    float t = 1.0f - c;
    double xyt = (double)(axis->y * (t * axis->x));
    double zs = (double)(axis->z * s);
    double x = axis->x;
    double xzt = (double)(axis->z * (t * axis->x));
    double ys = (double)(axis->y * s);
    Vector3 r;
    r.x = ((x * x - 1.0f) * t + 1.0f) * v->x + (xyt - zs) * v->y + (ys + xzt) * v->z;
    r.y = (xyt + zs) * v->x + ((axis->y * axis->y - 1.0f) * t + 1.0f) * v->y +
          (axis->y * t * axis->z - axis->x * s) * v->z;
    double zy = (axis->y * t * axis->z + axis->x * s) * v->y;
    r.z = zy + (xzt - ys) * v->x + ((axis->z * axis->z - 1.0f) * t + 1.0f) * v->z;
    *out = r;
    return out;
}
