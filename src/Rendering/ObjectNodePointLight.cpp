#include "../../include/GraphicsStructures/ObjectNodePointLight.h"
#include "Graphics/ISceneInstance.h"

namespace GraphicsStructures { struct Quad { unsigned int c[4]; }; }

// From src/Rendering/0x0053C870_GraphicsStructures_ObjectNodePointLight_Reach.cpp
// FUNCTION: 0x0053C870
float GraphicsStructures::ObjectNodePointLight::Reach()
{
    return radius;
}

// From src/Rendering/0x0053C880_GraphicsStructures_ObjectNodePointLight_SetIntensity.cpp
// FUNCTION: 0x0053C880
void GraphicsStructures::ObjectNodePointLight::SetIntensity(float intensity)
{
    this->intensity = intensity;
}

// From src/Rendering/0x0053C890_GraphicsStructures_ObjectNodePointLight_GetExportValue.cpp
// FUNCTION: 0x0053C890
void* GraphicsStructures::ObjectNodePointLight::GetExportValue(int tag, unsigned char *outOwnerValue)
{
    void* result;
    if (tag == 0x18) {
        result = &this->color;
    } else if (tag == 0x19) {
        result = &this->radius;
    } else {
        result = ObjectNodeLight::GetExportValue(tag, outOwnerValue);
    }
    if (outOwnerValue != 0) {
        *outOwnerValue = 0;
    }
    return result;
}

// From src/Rendering/0x0053C8D0_GraphicsStructures_ObjectNodePointLight_IsStatic.cpp
// FUNCTION: 0x0053C8D0
bool GraphicsStructures::ObjectNodePointLight::IsStatic() const
{
    return blueprint->isStatic;
}

// From src/Rendering/0x0053C960_GraphicsStructures_ObjectNodePointLight_GetMemoryFootprint.cpp
// FUNCTION: 0x0053C960
void GraphicsStructures::ObjectNodePointLight::GetMemoryFootprint(int *nodeBytes, int *otherBytes)
{
    int *puVar1 = nodeBytes;
    int *puVar2 = otherBytes;
    *puVar1 = 0;
    *puVar2 = 0;
    *puVar1 = *puVar1 + 0x1c0;
    ((GraphicsStructures::ObjectNode *)this)->GraphicsStructures::ObjectNode::GetMemoryFootprint((int *)&nodeBytes, (int *)&otherBytes);
    *puVar1 = *puVar1 + (unsigned int)nodeBytes;
    *puVar2 = *puVar2 + (unsigned int)otherBytes;
}

// From src/Rendering/0x0053CCA0_GraphicsStructures_ObjectNodePointLight_ObjectNodePointLight.cpp
// FUNCTION: 0x0053CCA0
GraphicsStructures::ObjectNodePointLight::ObjectNodePointLight(void *a, void *b)
    : ObjectNodeLight(a, b), radius(0.0f), intensity(1.0f), flickerMultiplier(1.0f), brightness(0.0f)
{
}

// From src/Rendering/0x0053CD60_GraphicsStructures_ObjectNodePointLight_ObjectNodePointLight.cpp
// FUNCTION: 0x0053CD60
GraphicsStructures::ObjectNodePointLight::~ObjectNodePointLight()
{
}

// From src/Rendering/0x0053CE10_GraphicsStructures_ObjectNodePointLight_SetColor.cpp
// FUNCTION: 0x0053CE10
void GraphicsStructures::ObjectNodePointLight::SetColor(const float* colour)
{
    if (object154->FindExportValueByTarget(color.v) == 0) {
        *(Quad*)color.v = *(const Quad*)colour;
    }
    RefreshBrightness();
}

// From src/Rendering/0x0053CE60_GraphicsStructures_ObjectNodePointLight_RefreshBrightness.cpp
// FUNCTION: 0x0053CE60
void GraphicsStructures::ObjectNodePointLight::RefreshBrightness()
{
    GraphicsStructures::ColorVec c;
    c.g = 0.0f;
    c.r = 0.0f;
    c.b = 0.0f;
    reinterpret_cast<GraphicsStructures::ObjectNodeLight *>(this)->Color(&c.g);
    brightness = (float)((fabs(c.b) + (fabs(c.g) + fabs(c.r))) / 3.0);
}

// From src/Rendering/0x0053D0E0_GraphicsStructures_ObjectNodePointLight_SetRadius.cpp
// FUNCTION: 0x0053D0E0
void GraphicsStructures::ObjectNodePointLight::SetRadius(float radius)
{
    GraphicsStructures::ExportValue *ev = this->object154->FindExportValueByTarget(&this->radius);
    if (ev != 0) {
        *ev->target = radius;
        return;
    }
    this->radius = radius;
}

// From src/Rendering/0x0053D280_GraphicsStructures_ObjectNodePointLight_Score.cpp
// FUNCTION: 0x0053D280
void GraphicsStructures::ObjectNodePointLight::Score(PositionRef center, float size, int room, int otherRoom)
{
    Math::Vector4f position;
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    GetPosition(&position.x);

    float reach = radius + size;
    Math::Vector4f delta;
    _mm_store_ps(&delta.x, _mm_sub_ps(_mm_load_ps(&position.x), _mm_load_ps(&center.point.x)));
    float distance = (delta.x * delta.x + delta.y * delta.y) + delta.z * delta.z;
    float reachSquared = reach * reach;
    if (distance > reachSquared) {
        score = 0.0f;
        return;
    }
    if (!PassesRoomTest(room) && (otherRoom == -1 || !PassesRoomTest(otherRoom))) {
        score = 0.0f;
        return;
    }

    distance = Math::FastSqrtNoRefine(distance);
    if (version == 0) {
        score = (float)fabs((double)intensity) * (float)(reach - distance);
        return;
    }
    if (version == 1) {
        score = (float)((reach - distance) * Math::ReciprocalNR(reach))
              * ((float)fabs((double)intensity) * brightness);
    }
}
