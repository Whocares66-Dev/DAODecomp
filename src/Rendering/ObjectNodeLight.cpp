// The original translation unit of the object 0x0053C850..0x0053D4E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/ObjectNodeLight.h"
#include "GraphicsStructures/ObjectNodePointLight.h"
#include "GraphicsStructures/ObjectNodeLightProbe.h"
#include "GraphicsStructures/ObjectNodeAmbientLight.h"
#include "CRoom.h"
#include "Math/Float4.h"
#include "Math/Matrix4x4f.h"
#include "Math/Math.h"
#include <math.h>
#include <string.h>
#include <xmmintrin.h>

static inline double AbsSum2(float a, float b)
{
    return fabs(a) + fabs(b);
}

static inline float RsqrtEstimate(float x)
{
    float r;
    _mm_store_ss(&r, _mm_rsqrt_ss(_mm_load_ss(&x)));
    return r;
}

// ILight's light name: the node's own name (this is the ILight at +0x180).
// FUNCTION: 0x0053C850
ECBase::ECString *GraphicsStructures::ObjectNodeLight::GetLightName()
{
    return ObjectNode::GetName();
}

// FUNCTION: 0x0053C860
void *GraphicsStructures::ObjectNodeLight::GetExportValue(int id, unsigned char *type)
{
    return GraphicsStructures::ObjectNode::GetExportValue(id, type);
}

// FUNCTION: 0x0053C870
float GraphicsStructures::ObjectNodePointLight::Reach()
{
    return radius;
}

// FUNCTION: 0x0053C880
void GraphicsStructures::ObjectNodePointLight::SetIntensity(float intensity)
{
    this->intensity = intensity;
}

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

// FUNCTION: 0x0053C8D0
bool GraphicsStructures::ObjectNodePointLight::IsStatic() const
{
    return static_cast<ObjectNodePointLightBlueprint *>(blueprint)->isStatic;
}

// FUNCTION: 0x0053C8E0
Multithreading::SynchSafePointer<Graphics::Texture> *GraphicsStructures::ObjectNodeLightProbe::GetEnvMapHandle()
{
    return &static_cast<ObjectNodeLightProbeBlueprint *>(blueprint)->envMapHandle;
}

// FUNCTION: 0x0053C8F0
Math::Matrix4x4f *GraphicsStructures::ObjectNodeLightProbe::GetIrradianceRed()
{
    return &static_cast<ObjectNodeLightProbeBlueprint *>(blueprint)->irradianceRed;
}

// FUNCTION: 0x0053C900
Math::Matrix4x4f *GraphicsStructures::ObjectNodeLightProbe::GetIrradianceGreen()
{
    return &static_cast<ObjectNodeLightProbeBlueprint *>(blueprint)->irradianceGreen;
}

// FUNCTION: 0x0053C910
Math::Matrix4x4f *GraphicsStructures::ObjectNodeLightProbe::GetIrradianceBlue()
{
    return &static_cast<ObjectNodeLightProbeBlueprint *>(blueprint)->irradianceBlue;
}

// FUNCTION: 0x0053C920
void *GraphicsStructures::ObjectNodeLightProbe::GetExportValue(int tag, unsigned char *outOwnerValue)
{
    return GraphicsStructures::ObjectNodeLight::GetExportValue(tag, outOwnerValue);
}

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

// FUNCTION: 0x0053C960
void GraphicsStructures::ObjectNodePointLight::GetMemoryFootprint(int *nodeBytes, int *otherBytes)
{
    int *puVar1 = nodeBytes;
    int *puVar2 = otherBytes;
    int baseNodeBytes;
    int baseOtherBytes;
    *puVar1 = 0;
    *puVar2 = 0;
    *puVar1 = *puVar1 + 0x1c0;
    GraphicsStructures::ObjectNode::GetMemoryFootprint(&baseNodeBytes, &baseOtherBytes);
    *puVar1 = *puVar1 + baseNodeBytes;
    *puVar2 = *puVar2 + baseOtherBytes;
}

// FUNCTION: 0x0053C9A0
void GraphicsStructures::ObjectNodeLightProbe::GetMemoryFootprint(int *nodeBytes, int *otherBytes)
{
    int *puVar1 = nodeBytes;
    int *puVar2 = otherBytes;
    int baseNodeBytes;
    int baseOtherBytes;
    *puVar1 = 0;
    *puVar2 = 0;
    *puVar1 = *puVar1 + 0x1a0;
    GraphicsStructures::ObjectNode::GetMemoryFootprint(&baseNodeBytes, &baseOtherBytes);
    *puVar1 = *puVar1 + baseNodeBytes;
    *puVar2 = *puVar2 + baseOtherBytes;
}

// FUNCTION: 0x0053C9E0
void GraphicsStructures::ObjectNodeAmbientLight::GetMemoryFootprint(int *nodeBytes, int *otherBytes)
{
    int *puVar1 = nodeBytes;
    int *puVar2 = otherBytes;
    int baseNodeBytes;
    int baseOtherBytes;
    *puVar1 = 0;
    *puVar2 = 0;
    *puVar1 = *puVar1 + 0x1b0;
    GraphicsStructures::ObjectNode::GetMemoryFootprint(&baseNodeBytes, &baseOtherBytes);
    *puVar1 = *puVar1 + baseNodeBytes;
    *puVar2 = *puVar2 + baseOtherBytes;
}

// FUNCTION: 0x0053CA20
inline __declspec(noinline) float __cdecl Math::FastSqrtNoRefine(float x)
{
    float zero = 0.0f;
    float result = (x <= zero) ? 0.0f : x * RsqrtEstimate(x);
    return result;
}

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

// FUNCTION: 0x0053CAD0 GraphicsStructures::ILight::`scalar deleting destructor'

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

// FUNCTION: 0x0053CB70 [thunk]:GraphicsStructures::ObjectNodeLight::`vector deleting destructor'
// FUNCTION: 0x0053CB80 [thunk]:GraphicsStructures::ObjectNodeLight::`vector deleting destructor'
// FUNCTION: 0x0053CB90 [thunk]:GraphicsStructures::ObjectNodeLight::`vector deleting destructor'
// FUNCTION: 0x0053CBA0 [thunk]:GraphicsStructures::ObjectNodeLight::`vector deleting destructor'

// FUNCTION: 0x0053CBB0
bool GraphicsStructures::ObjectNode::IsWorldPlacementBaked()
{
    return baked;
}

// FUNCTION: 0x0053CBC0
Math::Matrix4x4f *GraphicsStructures::ObjectNode::GetModelSpaceMatrix()
{
    return &modelSpaceMatrix;
}

// FUNCTION: 0x0053CBD0
Vector3f *GraphicsStructures::ObjectNode::GetLocalTranslation()
{
    return &localTranslationSum;
}

// FUNCTION: 0x0053CBE0
Physics::ISimulatableNode *GraphicsStructures::ObjectNode::GetSimulatableNode()
{
    return this;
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

// FUNCTION: 0x0053CC30
void GraphicsStructures::ObjectNodeLight::MarkPriority()
{
    priority = true;
}

// FUNCTION: 0x0053CC40
int GraphicsStructures::ObjectNodeLight::Get()
{
    return affectDomain;
}

namespace GraphicsStructures
{
// FUNCTION: 0x0053CC50
ObjectNodeLight::~ObjectNodeLight()
{
}

// ILight's GetPosition: this is the ILight at +0x180, so the world matrix (+0x60)
// is 0x120 back from it.
// FUNCTION: 0x0053CC90
void ObjectNodeLight::GetPosition(float *out)
{
    worldMatrix.GetTranslationDivW(out);
}

} // namespace GraphicsStructures

// FUNCTION: 0x0053CCA0
GraphicsStructures::ObjectNodePointLight::ObjectNodePointLight(Object *a, ObjectNodeBlueprint *b)
    : ObjectNodeLight(a, b), radius(0.0f), intensity(1.0f), flickerMultiplier(1.0f), brightness(0.0f)
{
}

// FUNCTION: 0x0053CD20 [thunk]:GraphicsStructures::ObjectNodePointLight::`vector deleting destructor'
// FUNCTION: 0x0053CD30 [thunk]:GraphicsStructures::ObjectNodePointLight::`vector deleting destructor'
// FUNCTION: 0x0053CD40 [thunk]:GraphicsStructures::ObjectNodePointLight::`vector deleting destructor'
// FUNCTION: 0x0053CD50 [thunk]:GraphicsStructures::ObjectNodePointLight::`vector deleting destructor'

// FUNCTION: 0x0053CD60
GraphicsStructures::ObjectNodePointLight::~ObjectNodePointLight()
{
}

// FUNCTION: 0x0053CD90
void GraphicsStructures::ObjectNodePointLight::Color(float *out)
{
    if (useVariationTint == 0)
    {
        memcpy(out, color.v, sizeof(color.v));
        return;
    }
    float *t = &owner->variationTint.x;
    out[0] = color.v[0] * t[0];
    out[1] = color.v[1] * t[1];
    out[2] = color.v[2] * t[2];
    out[3] = color.v[3] * t[3];
}

// ICF-folded with 0x0053CD90 above (same machine code).
void GraphicsStructures::ObjectNodeAmbientLight::Color(float *out)
{
    if (useVariationTint == 0)
    {
        memcpy(out, color.v, sizeof(color.v));
        return;
    }
    float *t = &owner->variationTint.x;
    out[0] = color.v[0] * t[0];
    out[1] = color.v[1] * t[1];
    out[2] = color.v[2] * t[2];
    out[3] = color.v[3] * t[3];
}

// FUNCTION: 0x0053CE10
void GraphicsStructures::ObjectNodePointLight::SetColor(const float *colour)
{
    if (owner->FindExportValueByTarget(color.v) == 0)
    {
        memcpy(color.v, colour, sizeof(color.v));
    }
    RefreshBrightness();
}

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

// FUNCTION: 0x0053CEC0
GraphicsStructures::ObjectNodeLightProbe::ObjectNodeLightProbe(Object *owner, ObjectNodeBlueprint *blueprint)
    : GraphicsStructures::ObjectNodeLight(owner, blueprint)
{
}

// FUNCTION: 0x0053CF00 [thunk]:GraphicsStructures::ObjectNodeLightProbe::`vector deleting destructor'
// FUNCTION: 0x0053CF10 [thunk]:GraphicsStructures::ObjectNodeLightProbe::`vector deleting destructor'
// FUNCTION: 0x0053CF20 [thunk]:GraphicsStructures::ObjectNodeLightProbe::`vector deleting destructor'
// FUNCTION: 0x0053CF30 [thunk]:GraphicsStructures::ObjectNodeLightProbe::`vector deleting destructor'

// FUNCTION: 0x0053CF40
GraphicsStructures::ObjectNodeLightProbe::~ObjectNodeLightProbe()
{
}

// FUNCTION: 0x0053CF70
GraphicsStructures::ObjectNodeAmbientLight::ObjectNodeAmbientLight(Object *owner, ObjectNodeBlueprint *blueprint)
    : GraphicsStructures::ObjectNodeLight(owner, blueprint)
{
}

// FUNCTION: 0x0053CFD0 [thunk]:GraphicsStructures::ObjectNodeAmbientLight::`vector deleting destructor'
// FUNCTION: 0x0053CFE0 [thunk]:GraphicsStructures::ObjectNodeAmbientLight::`vector deleting destructor'
// FUNCTION: 0x0053CFF0 [thunk]:GraphicsStructures::ObjectNodeAmbientLight::`vector deleting destructor'
// FUNCTION: 0x0053D000 [thunk]:GraphicsStructures::ObjectNodeAmbientLight::`vector deleting destructor'

// FUNCTION: 0x0053D010
GraphicsStructures::ObjectNodeAmbientLight::~ObjectNodeAmbientLight()
{
}

// FUNCTION: 0x0053D040
void GraphicsStructures::ObjectNodeAmbientLight::Score(const Math::Vector4f *position, float size, int room,
                                                       int otherRoom)
{
    Math::Float4 c;
    c.x = 0.0f;
    c.y = 0.0f;
    c.z = 0.0f;
    Color(&c.x);
    this->score = (AbsSum2(c.x, c.y) + fabs(c.z)) / 3.0;
}

// FUNCTION: 0x0053D0A0 GraphicsStructures::ObjectNodeLight::`scalar deleting destructor'
// FUNCTION: 0x0053D0C0 GraphicsStructures::ObjectNodePointLight::`scalar deleting destructor'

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

// FUNCTION: 0x0053D110 GraphicsStructures::ObjectNodeLightProbe::`scalar deleting destructor'
// FUNCTION: 0x0053D130 GraphicsStructures::ObjectNodeAmbientLight::`scalar deleting destructor'

// FUNCTION: 0x0053D150
void GraphicsStructures::ObjectNodeLight::SetRoom(IRoomLayout *roomArg)
{
    CRoom *r = static_cast<CRoom *>(roomArg);
    int id = -1;
    if (r)
        id = r->roomId;
    roomId = id;
    room = r;
    ECBase::ECDynArray<ObjectNode *> &nodes = children;
    for (ObjectNode **it = nodes.Begin(); it != nodes.End(); ++it)
        (*it)->SetRoom(r);
}

namespace GraphicsStructures
{
// FUNCTION: 0x0053D210
bool ObjectNodeLight::PassesRoomTest(int roomId)
{
    CRoom *currentRoom;
    if (roomId != -1)
    {
        currentRoom = room;
        if (currentRoom != 0)
        {
            if (roomId == this->roomId)
                return true;
            ECBase::ECDynArray<int> &list = currentRoom->lightVisList;
            unsigned int count = list.Count();
            if (count == 0)
                return false;
            if (count == 1)
            {
                if (*list.At(0) == -1)
                    return true;
            }
            return list.VectorContains(roomId) ? true : false;
        }
    }
    return true;
}

} // namespace GraphicsStructures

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
    Math::Vector4f d;
    Math::Vector4f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    GetPosition(&v.x);
    _mm_store_ps(&d.x, _mm_sub_ps(v.v, _mm_load_ps(&center->x)));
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
Quaternion *GraphicsStructures::ObjectNode::GetLocalRotation()
{
    return &localRotation;
}

// folded in the exe with Stub::ReturnZero (0x004137B0)
int Graphics::IAnimatableNode::vf30()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnTwo (0x004CCAE0)
int GraphicsStructures::ObjectNodeAmbientLight::vf10()
{
    return 2;
}

// the exe folds this trivial body with Stub::ReturnThree (0x004CE240)
int GraphicsStructures::ObjectNodeLightProbe::vf10()
{
    return 3;
}

// the exe folds this trivial body with Stub::ReturnOne (0x0079B310)
int GraphicsStructures::ObjectNodePointLight::vf10()
{
    return 1;
}
