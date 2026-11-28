#include "GraphicsStructures/ObjectNodeLightProbe.h"

namespace Math
{
float __cdecl FastSqrt(float x);
}

struct __declspec(align(16)) Vec4f
{
    float x, y, z, w;
};

// From
// src/Rendering/0x0053C8E0_GraphicsStructures_ObjectNodeLightProbe_GetEnvMapHandle.cpp
// FUNCTION: 0x0053C8E0
void *GraphicsStructures::ObjectNodeLightProbe::GetEnvMapHandle()
{
    return (char *)blueprint + 0x14c;
}

// From
// src/Rendering/0x0053C8F0_GraphicsStructures_ObjectNodeLightProbe_GetIrradianceRed.cpp
// FUNCTION: 0x0053C8F0
float *GraphicsStructures::ObjectNodeLightProbe::GetIrradianceRed()
{
    return (float *)((char *)this->blueprint + 0x160);
}

// From
// src/Rendering/0x0053C900_GraphicsStructures_ObjectNodeLightProbe_GetIrradianceGreen.cpp
// FUNCTION: 0x0053C900
float *GraphicsStructures::ObjectNodeLightProbe::GetIrradianceGreen()
{
    return (float *)((char *)this->blueprint + 0x1a0);
}

// From
// src/Rendering/0x0053C910_GraphicsStructures_ObjectNodeLightProbe_GetIrradianceBlue.cpp
// FUNCTION: 0x0053C910
float *GraphicsStructures::ObjectNodeLightProbe::GetIrradianceBlue()
{
    return (float *)((char *)this->blueprint + 0x1e0);
}

// From
// src/Rendering/0x0053C920_GraphicsStructures_ObjectNodeLightProbe_GetExportValue.cpp
// FUNCTION: 0x0053C920
void *GraphicsStructures::ObjectNodeLightProbe::GetExportValue(int tag, unsigned char *outOwnerValue)
{
    return GraphicsStructures::ObjectNodeLight::GetExportValue(tag, outOwnerValue);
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
// src/Rendering/0x0053CEC0_GraphicsStructures_ObjectNodeLightProbe_ObjectNodeLightProbe.cpp
// FUNCTION: 0x0053CEC0
GraphicsStructures::ObjectNodeLightProbe::ObjectNodeLightProbe(Object *owner, ObjectNodeBlueprint *blueprint)
    : GraphicsStructures::ObjectNodeLight(owner, blueprint)
{
}

// From
// src/Rendering/0x0053CF40_GraphicsStructures_ObjectNodeLightProbe_ObjectNodeLightProbe.cpp
// FUNCTION: 0x0053CF40
GraphicsStructures::ObjectNodeLightProbe::~ObjectNodeLightProbe()
{
}

// From
// src/Rendering/0x0053D3E0_GraphicsStructures_ObjectNodeLightProbe_Score.cpp
// FUNCTION: 0x0053D3E0
void GraphicsStructures::ObjectNodeLightProbe::Score(const Math::Vector4f *center, float unused, int roomA, int roomB)
{
    if (!PassesRoomTest(roomA))
    {
        if (roomB == -1 || !PassesRoomTest(roomB))
        {
            score = 0.0f;
            return;
        }
    }
    Vec4f d;
    Vec4f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    GetPosition(&v.x);
    _mm_store_ps(&d.x, _mm_sub_ps(_mm_load_ps(&v.x), _mm_load_ps(&center->x)));
    float s = Math::FastSqrt((d.x * d.x + d.y * d.y) + d.z * d.z);
    if (s == 0.0f)
    {
        s = 9.999999747378752e-06f;
    }
    float r;
    __m128 t = _mm_load_ss(&s);
    _mm_store_ss(&r, _mm_rcp_ss(t));
    r = (float)((2.0 - r * s) * r);
    score = r;
}
