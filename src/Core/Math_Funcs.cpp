// The original translation unit of the object 0x0052CFD0..0x0052D120 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// Keep this expression at x87 precision until the result is passed to SetLod.
#define SPEEDTREE_LOD_MAX(value, low) ((value) > (low) ? (value) : (low))
#define SPEEDTREE_LOD_MIN(value, high) ((value) < (high) ? (value) : (high))
#include "Angle.h"
#include <xmmintrin.h>
#include <math.h>

// From src/Core/0x004CB490_Math_ReciprocalNR.cpp

namespace Math
{
float __cdecl ReciprocalNR(float x);

}

#include "dao_vc8_intrin.h"
#include "SpeedTree.h"
#include "Graphics/Batch.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Renderer/ObjectNodeLightReference.h"
#include "GraphicsStructures/SpeedTreeModel.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "GraphicsStructures/SpeedTreeForest.h"
#include "GraphicsStructures/SpeedTreeInstance.h"
#include "GraphicsStructures/VertexElement.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include "GraphicsStructures/ObjectNodeLightProbe.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/GraphicsDriver.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Renderer/LightManagerDefault.h"
#include "Renderer/LightSlot.h"
#include "Math/Matrix4x4f.h"
#include "GraphicsStructures/SpeedTreeLibrary.h"
#include "Graphics/MaterialObjectManager.h"
#include "Renderer/VertexStreamList.h"
#include "String/String.h"
#include "GraphicsStructures/BillboardVertex.h"
#include "Math/VectorUA4f.h"

// The forest destructor inlines the array destructor and calls vector::_Tidy.
template __declspec(noinline) __declspec(nothrow) void std::vector<
    GraphicsStructures::SpeedTreeForest::ModelGroup *>::_Tidy();

template <> __forceinline ECBase::ECDynArray<GraphicsStructures::SpeedTreeForest::ModelGroup *>::~ECDynArray()
{
}

// The exe calls these out of line (empty 0x0086BEE0, folded across pointer
// element types).
template __declspec(noinline) bool std::vector<GraphicsStructures::SpeedTreeInstance *>::empty() const;

extern Eclipse::IGraphicsInternal *g_graphics;

extern float g_cutoffFade;

extern ECBase::ECDynArray<GraphicsStructures::SpeedTreeInstance *> g_fadedTreeInstances;

namespace
{
__forceinline int GetLightKind(GraphicsStructures::ILight *light)
{
    typedef int(__thiscall * LightKind)(GraphicsStructures::ILight *);
    return (*reinterpret_cast<LightKind **>(light))[4](light);
}

template <class T> __forceinline T *GetData(ECBase::ECDynArray<T> &a)
{
    return a.size() ? &*a.begin() : 0;
}

} // namespace

extern Math::Vector4f g_speedTreeCameraPosition;

extern Renderer::ICameraInternal *g_speedTreeCamera;

extern unsigned char g_captureMovie;

extern bool g_inUmbraDepthPass;

extern unsigned char g_depthPassColorWrite;

extern bool g_shadowPartitionActive;

namespace Math
{
// FUNCTION: 0x004EAD30
float __cdecl HomogeneousLength(float *v)
{
    __declspec(align(16)) float t[3];
    float zero = 0.0f;
    float scale = (v[3] != zero) ? 1.0f / v[3] : 1.0f;
    t[0] = v[0] * scale;
    t[1] = v[1] * scale;
    t[2] = v[2] * scale;
    float y = t[1];
    float x = t[0];
    float s = (x * x + y * y) + t[2] * t[2];
    return sqrtf(s);
}

int __cdecl IsWithinTolerance(float a, float b, float tol);

} // namespace Math

// FUNCTION: 0x004EDD70
float Angle::Wrap(float angle, float lo, float hi)
{
    float a = angle;
    while (a < lo)
    {
        a = (float)(a + 360.0);
    }
    while (hi < a)
    {
        a = (float)(a - 360.0);
    }
    return a;
}

// FUNCTION: 0x004EDDE0
int __cdecl Math::IsWithinTolerance(float a, float b, float tol)
{
    if (!(tol + a < b) && a - tol <= b)
    {
        return 1;
    }
    return 0;
}

namespace GraphicsStructures
{
// FUNCTION: 0x0052CFD0
unsigned char SpeedTreeForest::GetWorldBoundingSphere(Math::Sphere *sphere)
{
    sphere->operator=(this->bounds);
    return true;
}

#undef SPEEDTREE_LOD_MIN
#undef SPEEDTREE_LOD_MAX

} // namespace GraphicsStructures

static __forceinline void SetMin(Math::AABB &box, float v)
{
    box.min.x = v;
    box.min.y = v;
    box.min.z = v;
    box.UpdateCenter();
}

static __forceinline void SetMax(Math::AABB &box, float v)
{
    box.max.x = v;
    box.max.y = v;
    box.max.z = v;
    box.UpdateCenter();
}

namespace SpeedTree
{
extern Math::VectorUA4f CameraAngles; // 0x00C31708

}

namespace GraphicsStructures
{
unsigned int __cdecl GetVertexStride(VertexElement *elements); // 0x0053AFF0

static __forceinline void *ParameterName(const ECBase::ECString &name)
{
    return const_cast<ECBase::ECString *>(&name);
}

} // namespace GraphicsStructures

#include "dao_x87.h"

namespace Math
{
float __cdecl SineEaseLookup(float t);

float __cdecl FastSqrt(float x);

} // namespace Math

static __forceinline float Rsqrt(float x)
{
    float r;
    _mm_store_ss(&r, _mm_rsqrt_ss(_mm_load_ss(&x)));
    r = r * ((3.0 - r * r * x) * 0.5);
    return r;
}

// FUNCTION: 0x0052CFF0
float __cdecl Math::FastSqrt(float x)
{
    float zero = 0.0f;
    float result = (x <= zero) ? 0.0f : x * Rsqrt(x);
    return result;
}

namespace Math
{
float __cdecl FastSqrtNoRefine(float x);

}

static __forceinline float RsqrtEstimate(float x)
{
    float r;
    _mm_store_ss(&r, _mm_rsqrt_ss(_mm_load_ss(&x)));
    return r;
}

#include "Math/SineFade.h"

// From src/Core/0x005CBC90_Math_SineEase.cpp
// FUNCTION: 0x005CBC90
float Math::SineEase::operator()(const float &from, const float &to, float t)
{
    float x = (float)(t * 3.1415927410125732 - 1.5707963705062866);
    float s = (float)sin(x);
    float h = (float)((s + 1.0) * 0.5);
    return (to - from) * h + from;
}

namespace Math
{
float __stdcall Lerp(float a, float b, float t);

}

// FUNCTION: 0x005CC4D0
void Math::SineFade::Advance(float dt)
{
    float zero = 0.0f;
    float one = 1.0f;
    if (duration > zero && elapsed < duration)
    {
        elapsed += dt;
        if (duration < elapsed)
        {
            elapsed = duration;
        }
        fraction = elapsed / duration;
        if (fraction >= one)
        {
            fraction = one;
            active = false;
        }
        current = ease(from, to, fraction);
    }
}

// FUNCTION: 0x0063BF60
float __stdcall Math::Lerp(float a, float b, float t)
{
    return b + a * (t - b);
}

namespace Math
{
float __stdcall InverseLerp(float a, float b, float c);

}

// FUNCTION: 0x0063BF80
float __stdcall Math::InverseLerp(float a, float b, float c)
{
    return (a - b) / (c - b);
}

namespace Math
{
float __cdecl Clamp(float value, float maximum, float minimum);

}

#define MAXM(a, b) (((a) > (b)) ? (a) : (b))
#define MINM(a, b) (((a) < (b)) ? (a) : (b))

namespace Math
{
unsigned short *__cdecl FloatsToHalfFloats(unsigned short *dest, const float *source, unsigned int count);

}

// FUNCTION: 0x00A28440
unsigned short *__cdecl Math::FloatsToHalfFloats(unsigned short *dest, const float *source, unsigned int count)
{
    unsigned int i = 0;
    if (i < count)
    {
        do
        {
            unsigned short &half = dest[i];
            half = 0;
            half |= (*reinterpret_cast<const unsigned int *>(&source[i]) >> 16) & 0x8000;

            int exponent = static_cast<int>((*reinterpret_cast<const unsigned int *>(&source[i]) >> 23) & 0xff) - 112;
            if (exponent < 0)
            {
                exponent = 0;
            }
            int exponentBits = (exponent & 0x1f) << 10;

            int mantissa = *reinterpret_cast<const unsigned int *>(&source[i]) & 0x7fffff;
            int roundBit = (mantissa >> 12) & 1;
            mantissa = (mantissa >> 13) & 0x3ff;
            if (roundBit != 0)
            {
                if (mantissa < 0x3ff)
                {
                    ++mantissa;
                }
                else if (exponentBits < 0x1f)
                {
                    mantissa = 0;
                    ++exponentBits;
                }
            }
            half |= static_cast<unsigned short>(exponentBits);
            half |= static_cast<unsigned short>(mantissa);
            ++i;
        } while (i < count);
    }
    return dest;
}

namespace Math
{
float SphereVolume(float radius);

}

// FUNCTION: 0x00A2C4F0
float Math::SphereVolume(float radius)
{
    return (float)(radius * 4.188790446185777 * radius * radius);
}

namespace Math
{
float __cdecl BoxVolume(float *extents);

}

// FUNCTION: 0x00A2C510
float __cdecl Math::BoxVolume(float *extents)
{
    return extents[1] * extents[0] * extents[2];
}

namespace Math
{
float __cdecl SphereVolume(float radius);

float __cdecl CapsuleVolume(float length, float radius);

} // namespace Math

// FUNCTION: 0x00A2C530
float __cdecl Math::CapsuleVolume(float length, float radius)
{
    float fVar1;

    fVar1 = SphereVolume(radius);
    return radius * 3.1415927410125732 * radius * length + fVar1;
}
