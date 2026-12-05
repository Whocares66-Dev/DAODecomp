#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/ObjectNodeLightProbe.h"

namespace Math
{
float __cdecl FastSqrt(float x);
}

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
