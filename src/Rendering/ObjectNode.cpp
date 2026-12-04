// The original translation unit of the object 0x0053C9E0..0x0053CC40 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GraphicsStructures/ObjectNodeAmbientLight.h"
#include "Angle.h"
#include <xmmintrin.h>
#include <math.h>
#include "Math/Matrix4x4f.h"
#include "Math/Vector3f.h"
#include "GraphicsStructures/ObjectNodeLight.h"
#include "CRoom.h"
#include "IRoomLayout.h"
#include "Graphics/GraphicsDriver.h"
#include "Math/VectorUA4f.h"
#include <vector>
#include <string>
#include "GraphicsStructures/ObjectNode.h"
#include "Physics/PhysicsObject.h"
#include "Quaternion.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/Morph.h"
#include "dao_x87.h"
#include "Math/SineFade.h"

static __forceinline double AbsSum2(float a, float b)
{
    return (float)fabs(a) + (float)fabs(b);
}

// From src/Core/0x004CB490_Math_ReciprocalNR.cpp

namespace Math
{
float __cdecl ReciprocalNR(float x);

}

extern const float g_zeroMatrix4x4[16];

// The original object 0x004D3360..0x004D4210 (tools/tu_map.py;
// dev/2026-11-24-tu-restore-2.md): Math::Matrix4x4f members with Gff4's two
// matrix byte-swappers, in the exe's order. Its STL COMDATs
// (basic_ostream::flush, sentry) come from the headers.

// Take the address of the header's inline copy assignment to emit its COMDAT.
typedef Math::Matrix4x4f &(Math::Matrix4x4f::*MatrixCopyAssignment)(const Math::Matrix4x4f &);

class OwnerSub
{
  public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf1A();
    virtual void vf1B();
    virtual void vf1C();
    virtual void vf1D();
    virtual void vf1E();
    virtual void vf1F();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual unsigned char GetFlags();
};

class PhysicsActor
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf4C(void *other);
};

namespace GraphicsStructures
{
class VSlots
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C(void *visitor);
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38(void *visitor);
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70(void *visitor);
};

class Visitor
{
  public:
    int pad0[9];
    unsigned flags; // +0x24
};

} // namespace GraphicsStructures

extern ECBase::ECString g_emptyString;

struct MorphTmp
{
    float x, y, z, w;
};

__forceinline void CopyMatrix(Math::Matrix4x4f *d, const Math::Matrix4x4f *s)
{
    _mm_store_ps(&d->m00, _mm_load_ps(&s->m00));
    _mm_store_ps(&d->m10, _mm_load_ps(&s->m10));
    _mm_store_ps(&d->m20, _mm_load_ps(&s->m20));
    _mm_store_ps(&d->m30, _mm_load_ps(&s->m30));
}

// From
// src/Rendering/0x0053C9E0_GraphicsStructures_ObjectNodeAmbientLight_GetMemoryFootprint.cpp
// FUNCTION: 0x0053C9E0
void GraphicsStructures::ObjectNodeAmbientLight::GetMemoryFootprint(int *nodeBytes, int *otherBytes)
{
    int *puVar1 = nodeBytes;
    int *puVar2 = otherBytes;
    *puVar1 = 0;
    *puVar2 = 0;
    *puVar1 = *puVar1 + 0x1b0;
    GraphicsStructures::ObjectNode::GetMemoryFootprint((int *)&nodeBytes, (int *)&otherBytes);
    *puVar1 = *puVar1 + (unsigned int)nodeBytes;
    *puVar2 = *puVar2 + (unsigned int)otherBytes;
}

namespace Math
{
int __cdecl IsWithinTolerance(float a, float b, float tol);

}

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

// FUNCTION: 0x0053CA20
float __cdecl Math::FastSqrtNoRefine(float x)
{
    float zero = 0.0f;
    float result = (x <= zero) ? 0.0f : x * RsqrtEstimate(x);
    return result;
}

namespace Math
{
float __stdcall Lerp(float a, float b, float t);

float __stdcall InverseLerp(float a, float b, float c);

float __cdecl Clamp(float value, float maximum, float minimum);

} // namespace Math

#define MAXM(a, b) (((a) > (b)) ? (a) : (b))
#define MINM(a, b) (((a) < (b)) ? (a) : (b))

namespace Math
{
unsigned short *__cdecl FloatsToHalfFloats(unsigned short *dest, const float *source, unsigned int count);

float SphereVolume(float radius);

float __cdecl BoxVolume(float *extents);

float __cdecl SphereVolume(float radius);

float __cdecl CapsuleVolume(float length, float radius);

} // namespace Math

namespace Endian
{
void SwapUInt32Array(void *data, unsigned int count);

}

// From src/Core/0x0053CA70_Math_Matrix4x4f_GetTranslationDivW.cpp
// FUNCTION: 0x0053CA70
void Math::Matrix4x4f::GetTranslationDivW(float *out)
{
    float w = Floats()[15];
    float r;
    _mm_store_ss(&r, _mm_rcp_ss(_mm_load_ss(&w)));
    float f = (2.0 - r * w) * r;
    out[0] = f * Floats()[3];
    out[1] = Floats()[7] * f;
    out[2] = f * Floats()[11];
}

// From
// src/Rendering/0x0053CAF0_GraphicsStructures_ObjectNodeLight_ObjectNodeLight.cpp
// FUNCTION: 0x0053CAF0
GraphicsStructures::ObjectNodeLight::ObjectNodeLight(Object *owner, ObjectNodeBlueprint *blueprint)
    : ObjectNode(owner, blueprint)
{
    score = 0.0f;
    room = 0;
    affectDomain = 0;
    priority = false;
    canBeOccluded = false;
    version = 0;
    mmhId = -1;
}

// FUNCTION: 0x0053CBB0
bool GraphicsStructures::ObjectNode::IsWorldPlacementBaked()
{
    return baked;
}

// FUNCTION: 0x0053CBC0
int *GraphicsStructures::ObjectNode::GetModelSpaceMatrix()
{
    return (int *)&modelSpaceMatrix;
}

// FUNCTION: 0x0053CBD0
int *GraphicsStructures::ObjectNode::GetLocalTranslation()
{
    return (int *)&localTranslationSum;
}

// FUNCTION: 0x0053CBE0
void *GraphicsStructures::ObjectNode::GetSimulatableNode()
{
    if (this != 0)
    {
        return static_cast<Physics::ISimulatableNode *>(this);
    }
    return 0;
}

// FUNCTION: 0x0053CBF0
Physics::PhysicsActor *GraphicsStructures::ObjectNode::GetPhysicsActor()
{
    return physicsActor;
}

// FUNCTION: 0x0053CC00
Physics::ISimulatable *GraphicsStructures::ObjectNode::GetOwnerSimulatable()
{
    return owner;
}

// FUNCTION: 0x0053CC20
void GraphicsStructures::ObjectNode::ClearPhysicsActor()
{
    physicsActor = 0;
}

template <>
__declspec(noinline) void std::vector<GraphicsStructures::ObjectNode *>::push_back(
    GraphicsStructures::ObjectNode *const &v)
{
    if (_Mylast != _Myend)
        *_Mylast++ = v;
    else
    {
        GraphicsStructures::ObjectNode *copy = v;
        _Insert_n(end(), 1, copy);
    }
}

// From
// src/Rendering/0x0053CC30_GraphicsStructures_ObjectNodeLight_MarkPriority.cpp
// FUNCTION: 0x0053CC30
void GraphicsStructures::ObjectNodeLight::MarkPriority()
{
    priority = true;
}

template <class T> __forceinline T *RangeEnd(ECBase::ECDynArray<T> &v)
{
    return v.size() != 0 ? &*(v.end() - 1) + 1 : 0;
}

// FUNCTION: 0x0086B4D0
int GraphicsStructures::ObjectNode::GetAssignedRoomId()
{
    return roomId;
}

// the exe folds this trivial body with Stub::ReturnTwo (0x004CCAE0)
int GraphicsStructures::ObjectNodeLight::GetKind()
{
    return 2;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
int GraphicsStructures::ObjectNode::GetKind()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
int GraphicsStructures::ObjectNodeLight::vf10()
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void GraphicsStructures::ObjectNode::ClearAttachDependency()
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void GraphicsStructures::ObjectNode::DeleteAttachDependency()
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void GraphicsStructures::ObjectNodeLight::RefreshBrightness()
{
}

// folded in the exe with Stub::ReturnZero (0x004137B0)
Graphics::IRenderableNode *Graphics::IAnimatableNode::vf2C()
{
    return 0;
}

// folded in the exe with Graphics::MaterialPass::GetVertexStreamMask (0x00503960)
int *GraphicsStructures::ObjectNode::GetVertexStreamMask()
{
    return reinterpret_cast<int *>(&localRotation);
}

// folded in the exe with SmartData::Attribute::Get (0x0053CC40)
int GraphicsStructures::ObjectNodeLight::Get()
{
    return affectDomain;
}

// folded in the exe with Stub::ReturnZero (0x004137B0)
int Graphics::IAnimatableNode::vf30()
{
    return 0;
}
