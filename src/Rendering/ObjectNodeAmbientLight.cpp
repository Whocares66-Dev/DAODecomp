// The original translation unit of the object 0x0053C930..0x0053C9E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GraphicsStructures/ObjectNodeAmbientLight.h"

static __forceinline double AbsSum2(float a, float b)
{
    return (float)fabs(a) + (float)fabs(b);
}

#include "GraphicsStructures/ObjectNodePointLight.h"
#include <string.h>
#include "GraphicsStructures/ObjectNodeLightProbe.h"

namespace Math
{
float __cdecl FastSqrt(float x);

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
