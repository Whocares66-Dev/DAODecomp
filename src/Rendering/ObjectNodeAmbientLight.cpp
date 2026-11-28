#include "GraphicsStructures/ObjectNodeAmbientLight.h"

static __forceinline double AbsSum2(float a, float b)
{
    return (float)fabs(a) + (float)fabs(b);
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

// From
// src/Rendering/0x0053CF70_GraphicsStructures_ObjectNodeAmbientLight_ObjectNodeAmbientLight.cpp
// FUNCTION: 0x0053CF70
GraphicsStructures::ObjectNodeAmbientLight::ObjectNodeAmbientLight(Object *owner, ObjectNodeBlueprint *blueprint)
    : GraphicsStructures::ObjectNodeLight(owner, blueprint)
{
}

// From
// src/Rendering/0x0053D010_GraphicsStructures_ObjectNodeAmbientLight_ObjectNodeAmbientLight.cpp
// FUNCTION: 0x0053D010
GraphicsStructures::ObjectNodeAmbientLight::~ObjectNodeAmbientLight()
{
}

// From
// src/Rendering/0x0053D040_GraphicsStructures_ObjectNodeAmbientLight_Score.cpp
// FUNCTION: 0x0053D040
void GraphicsStructures::ObjectNodeAmbientLight::Score(const Math::Vector4f *position, float size, int room,
                                                       int otherRoom)
{
    struct
    {
        float x, y, z, w;
    } c;
    c.x = 0.0f;
    c.y = 0.0f;
    c.z = 0.0f;
    ((GraphicsStructures::ObjectNodeLight *)this)->Color(&c.x);
    this->score = (AbsSum2(c.x, c.y) + (float)fabs(c.z)) / 3.0;
}
