#include "GraphicsStructures/ObjectNodePointLight.h"

#include <string.h>

// From
// src/Rendering/0x0053C870_GraphicsStructures_ObjectNodePointLight_Reach.cpp
// FUNCTION: 0x0053C870
float GraphicsStructures::ObjectNodePointLight::Reach()
{
    return radius;
}

// From
// src/Rendering/0x0053C880_GraphicsStructures_ObjectNodePointLight_SetIntensity.cpp
// FUNCTION: 0x0053C880
void GraphicsStructures::ObjectNodePointLight::SetIntensity(float intensity)
{
    this->intensity = intensity;
}

// From
// src/Rendering/0x0053C890_GraphicsStructures_ObjectNodePointLight_GetExportValue.cpp
// FUNCTION: 0x0053C890
void *GraphicsStructures::ObjectNodePointLight::GetExportValue(int tag, unsigned char *outOwnerValue)
{
    void *result;
    if (tag == 0x18)
    {
        result = &this->color;
    }
    else if (tag == 0x19)
    {
        result = &this->radius;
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
// src/Rendering/0x0053C8D0_GraphicsStructures_ObjectNodePointLight_IsStatic.cpp
// FUNCTION: 0x0053C8D0
bool GraphicsStructures::ObjectNodePointLight::IsStatic() const
{
    return ((ObjectNodePointLightBlueprint *)blueprint)->isStatic;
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

// From
// src/Rendering/0x0053CCA0_GraphicsStructures_ObjectNodePointLight_ObjectNodePointLight.cpp
// FUNCTION: 0x0053CCA0
GraphicsStructures::ObjectNodePointLight::ObjectNodePointLight(Object *a, ObjectNodeBlueprint *b)
    : ObjectNodeLight(a, b), radius(0.0f), intensity(1.0f), flickerMultiplier(1.0f), brightness(0.0f)
{
}

// From
// src/Rendering/0x0053CD60_GraphicsStructures_ObjectNodePointLight_ObjectNodePointLight.cpp
// FUNCTION: 0x0053CD60
GraphicsStructures::ObjectNodePointLight::~ObjectNodePointLight()
{
}

// From
// src/Rendering/0x0053CE10_GraphicsStructures_ObjectNodePointLight_SetColor.cpp
// FUNCTION: 0x0053CE10
void GraphicsStructures::ObjectNodePointLight::SetColor(const float *colour)
{
    if (owner->FindExportValueByTarget(color.v) == 0)
    {
        memcpy(color.v, colour, sizeof(color.v));
    }
    RefreshBrightness();
}

// From
// src/Rendering/0x0053CE60_GraphicsStructures_ObjectNodePointLight_RefreshBrightness.cpp
// FUNCTION: 0x0053CE60
void GraphicsStructures::ObjectNodePointLight::RefreshBrightness()
{
    float c[4];
    c[0] = 0.0f;
    c[1] = 0.0f;
    c[2] = 0.0f;
    Color(c);
    brightness = (float)((fabs(c[2]) + (fabs(c[0]) + fabs(c[1]))) / 3.0);
}

// From
// src/Rendering/0x0053D0E0_GraphicsStructures_ObjectNodePointLight_SetRadius.cpp
// FUNCTION: 0x0053D0E0
void GraphicsStructures::ObjectNodePointLight::SetRadius(float radius)
{
    GraphicsStructures::ExportValue *ev = this->owner->FindExportValueByTarget(&this->radius);
    if (ev != 0)
    {
        *ev->target = radius;
        return;
    }
    this->radius = radius;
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
// src/Rendering/0x0053D280_GraphicsStructures_ObjectNodePointLight_Score.cpp
// FUNCTION: 0x0053D280
void GraphicsStructures::ObjectNodePointLight::Score(const Math::Vector4f *center, float size, int room, int otherRoom)
{
    Math::Vector4f position;
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    GetPosition(&position.x);

    float reach = radius + size;
    Math::Vector4f delta;
    delta.v = _mm_sub_ps(position.v, center->v);
    float distance = (delta.x * delta.x + delta.y * delta.y) + delta.z * delta.z;
    float reachSquared = reach * reach;
    if (distance > reachSquared)
    {
        score = 0.0f;
        return;
    }
    if (!PassesRoomTest(room) && (otherRoom == -1 || !PassesRoomTest(otherRoom)))
    {
        score = 0.0f;
        return;
    }

    distance = Math::FastSqrtNoRefine(distance);
    if (version == 0)
    {
        score = (float)fabs((double)intensity) * (float)(reach - distance);
        return;
    }
    if (version == 1)
    {
        score = (float)((reach - distance) * Math::ReciprocalNR(reach)) * ((float)fabs((double)intensity) * brightness);
    }
}
