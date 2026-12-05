// The original translation unit of the object 0x0053C930..0x0053CA20 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/ObjectNodeAmbientLight.h"
#include "GraphicsStructures/ObjectNodePointLight.h"
#include <string.h>
#include "GraphicsStructures/ObjectNodeLightProbe.h"

namespace Math
{
float __cdecl FastSqrt(float x);

}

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

__declspec(align(16)) extern const float g_zeroMatrix4x4[16];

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
// src/Rendering/0x0053C930_GraphicsStructures_ObjectNodeAmbientLight_GetExportValue.cpp
// FUNCTION: 0x0053C930
void *GraphicsStructures::ObjectNodeAmbientLight::GetExportValue(int tag, unsigned char *outOwnerValue)
{
    void *result;
    if (tag == 0x18)
    {
        result = &this->color;
    }
    else
    {
        result = ObjectNodeLight::GetExportValue(tag, outOwnerValue);
    }
    if (outOwnerValue != 0)
    {
        *outOwnerValue = 0;
    }
    return result;
}

// From
// src/Rendering/0x0053C960_GraphicsStructures_ObjectNodePointLight_GetMemoryFootprint.cpp
// FUNCTION: 0x0053C960
void GraphicsStructures::ObjectNodePointLight::GetMemoryFootprint(int *nodeBytes, int *otherBytes)
{
    int *puVar1 = nodeBytes;
    int *puVar2 = otherBytes;
    *puVar1 = 0;
    *puVar2 = 0;
    *puVar1 = *puVar1 + 0x1c0;
    ((GraphicsStructures::ObjectNode *)this)
        ->GraphicsStructures::ObjectNode::GetMemoryFootprint((int *)&nodeBytes, (int *)&otherBytes);
    *puVar1 = *puVar1 + (unsigned int)nodeBytes;
    *puVar2 = *puVar2 + (unsigned int)otherBytes;
}

// This body matches Math_Funcs.cpp. Seeing it in this TU lets VC8 reload center
// after GetPosition while keeping the square root call out of line.
static __forceinline float RsqrtEstimate(float x)
{
    float r;
    _mm_store_ss(&r, _mm_rsqrt_ss(_mm_load_ss(&x)));
    return r;
}

inline __declspec(noinline) float __cdecl Math::FastSqrtNoRefine(float x)
{
    float zero = 0.0f;
    float result = (x <= zero) ? 0.0f : x * RsqrtEstimate(x);
    return result;
}

// From
// src/Rendering/0x0053C9A0_GraphicsStructures_ObjectNodeLightProbe_GetMemoryFootprint.cpp
// FUNCTION: 0x0053C9A0
void GraphicsStructures::ObjectNodeLightProbe::GetMemoryFootprint(int *nodeBytes, int *otherBytes)
{
    int *puVar1 = nodeBytes;
    int *puVar2 = otherBytes;
    *puVar1 = 0;
    *puVar2 = 0;
    *puVar1 = *puVar1 + 0x1a0;
    reinterpret_cast<GraphicsStructures::ObjectNode *>(reinterpret_cast<char *>(this))
        ->ObjectNode::GetMemoryFootprint((int *)&nodeBytes, (int *)&otherBytes);
    *puVar1 = *puVar1 + (unsigned int)nodeBytes;
    *puVar2 = *puVar2 + (unsigned int)otherBytes;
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

float EmitFastSqrtNoRefine(float x);
