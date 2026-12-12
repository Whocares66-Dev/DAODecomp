// The original translation unit of the object 0x0055D760..0x0055F1E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Graphics/MemoryFootprintTally.h"
#include "IRoomLayout.h"
#include "CRoom.h"
#include "Math/Vector3f.h"
#include "Math/Point4f.h"
#include "Graphics/GraphicsDriver.h"
#include "Math/VectorUA4f.h"
#include <vector>
#include <string>
#include "GraphicsStructures/ObjectNode.h"
#include "Renderer/EclipseUmbraScene.h"
#include "Physics/PhysicsObject.h"
#include "Physics/RigidBodyPrototype.h"
#include "Quaternion.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/Morph.h"

extern ECBase::ECString g_emptyString;

namespace GraphicsStructures
{

// FUNCTION: 0x0055D760
ECBase::ECString *ObjectNode::GetName()
{
    return blueprint->GetAddress_0xC0();
}

// FUNCTION: 0x0055D770
int __cdecl GetExportValueId(ECBase::ECString *name)
{
    if (name->EqualsNoCase(L"Rotation") == true)
        return 0;
    if (name->EqualsNoCase(L"Translation") == true)
        return 1;
    if (name->EqualsNoCase(L"Scale") == true)
        return 27;
    if (name->EqualsNoCase(L"GOBRotation") == true)
        return 4;
    if (name->EqualsNoCase(L"GOBTranslation") == true)
        return 5;
    if (name->EqualsNoCase(L"GOBScale") == true)
        return 26;
    if (name->EqualsNoCase(L"MinBBox") == true)
        return 2;
    if (name->EqualsNoCase(L"MaxBBox") == true)
        return 3;
    if (name->EqualsNoCase(L"Life") == true)
        return 6;
    if (name->EqualsNoCase(L"LifeRange") == true)
        return 7;
    if (name->EqualsNoCase(L"Birthrate") == true)
        return 8;
    if (name->EqualsNoCase(L"BirthrateRange") == true)
        return 9;
    if (name->EqualsNoCase(L"InitialSpeed") == true)
        return 10;
    if (name->EqualsNoCase(L"InitialSpeedRange") == true)
        return 11;
    if (name->EqualsNoCase(L"Acceleration") == true)
        return 12;
    if (name->EqualsNoCase(L"GravityMultiplier") == true)
        return 13;
    if (name->EqualsNoCase(L"InitialRotationSpeed") == true)
        return 14;
    if (name->EqualsNoCase(L"InitialRotationSpeedRange") == true)
        return 15;
    if (name->EqualsNoCase(L"RotationalAcceleration") == true)
        return 31;
    if (name->EqualsNoCase(L"SpawnSpreadX") == true)
        return 16;
    if (name->EqualsNoCase(L"SpawnSpreadY") == true)
        return 17;
    if (name->EqualsNoCase(L"MovementSpreadX") == true)
        return 18;
    if (name->EqualsNoCase(L"MovementSpreadY") == true)
        return 19;
    if (name->EqualsNoCase(L"InvMovementSpreadUpdateDelay") == true)
        return 20;
    if (name->EqualsNoCase(L"ScaleRange") == true)
        return 21;
    if (name->EqualsNoCase(L"TargetAttraction") == true)
        return 22;
    if (name->EqualsNoCase(L"TargetRadius") == true)
        return 23;
    if (name->EqualsNoCase(L"AgeMapColorMultiplier") == true)
        return 28;
    if (name->EqualsNoCase(L"AgeMapScaleXMultiplier") == true)
        return 29;
    if (name->EqualsNoCase(L"AgeMapScaleYMultiplier") == true)
        return 30;
    if (name->EqualsNoCase(L"WorldAxisAcceleration") == true)
        return 32;
    if (name->EqualsNoCase(L"Color") == true)
        return 24;
    if (name->EqualsNoCase(L"Radius") == true)
        return 25;
    if (name->EqualsNoCase(L"RemoteMaterialTintColor") == true)
        return 33;
    if (name->EqualsNoCase(L"RemoteMaterialFresnelFalloff") == true)
        return 34;
    if (name->EqualsNoCase(L"RemoteMaterialAlpha") == true)
        return 35;
    if (name->EqualsNoCase(L"MaterialColor"))
        return 36;
    return name->EqualsNoCase(L"SplatColorMultiplier") ? 37 : -1;
}

} // namespace GraphicsStructures

// FUNCTION: 0x0055DAE0
void GraphicsStructures::ObjectNode::GetWorldRotation(float *quat4)
{
    worldMatrix.ToQuaternion(quat4, owner->GetScale());
}

// FUNCTION: 0x0055DB10
void GraphicsStructures::ObjectNode::UpdateAndGetWorldRotation(float *quat4)
{
    owner->UpdateTransforms(0);
    worldMatrix.ToQuaternion(quat4, owner->GetScale());
}

// FUNCTION: 0x0055DB50
bool GraphicsStructures::ObjectNode::EnsureTransformsUpdated()
{
    return owner->UpdateTransforms(0);
}

// FUNCTION: 0x0055DB70
void GraphicsStructures::ObjectNode::MarkPhysicsMoved()
{
    owner->placeChanged = true;
    owner->transformsPending = true;
    dirty = true;
}

// FUNCTION: 0x0055DBA0
void GraphicsStructures::ObjectNode::SetPhysicsActor(Physics::PhysicsActor *actor)
{
    if (physicsActor != 0)
    {
        owner->ReleaseNodePhysicsActor(physicsActor);
    }
    physicsActor = actor;
}

// FUNCTION: 0x0055DBE0
void *GraphicsStructures::ObjectNode::GetExportValue(int tag, unsigned char *outOwnerValue)
{
    void *result = 0;
    unsigned char flag = 0;
    switch (tag)
    {
    case 0:
        result = &localRotation;
        break;
    case 1:
        result = &animationTranslation;
        break;
    case 0x1b:
        result = &localScale;
        break;
    case 4:
        result = &owner->orientation;
        flag = 1;
        break;
    case 5:
        result = &owner->place;
        flag = 1;
        break;
    case 0x1a:
        result = &owner->scale;
        flag = 1;
        break;
    case 2:
        result = &owner->boundsMin;
        flag = 1;
        break;
    case 3:
        result = &owner->boundsMax;
        flag = 1;
        break;
    }
    if (outOwnerValue != 0)
    {
        *outOwnerValue = flag;
    }
    return result;
}

// FUNCTION: 0x0055DCB0
ECBase::ECDynArray<Math::VectorUA4f> *GraphicsStructures::ObjectNode::SetVector4ArrayParameter(
    const ECBase::ECString *name, ECBase::ECDynArray<Math::VectorUA4f> *values)
{
    if (materialInstance == 0)
    {
        return 0;
    }
    materialInstance->SetVector4ArrayParameter(name, values, false);
    return materialInstance->GetVector4ArrayParameter(name);
}

// FUNCTION: 0x0055DCF0
Graphics::Batch *GraphicsStructures::ObjectNode::GetDrawBatch()
{
    if (drawBatch != 0)
    {
        return drawBatch;
    }
    return blueprint->drawBatch;
}

// FUNCTION: 0x0055DD10 Graphics::IAnimatableNode::~IAnimatableNode

// FUNCTION: 0x0055DD40 FacialAnimation::IFaceAnimatableNode::~IFaceAnimatableNode

// FUNCTION: 0x0055DD70
void GraphicsStructures::ObjectNode::GetBindMatrices(float *bind16, float *inverseBind16)
{
    const Math::Matrix4x4f *bind = static_cast<const Math::Matrix4x4f *>(blueprint->GetAddress_0x40());
    *(Math::Matrix4x4f *)bind16 = *bind;
    const Math::Matrix4x4f *inverse = static_cast<const Math::Matrix4x4f *>(blueprint->GetAddress_0x80());
    *(Math::Matrix4x4f *)inverseBind16 = *inverse;
}

// FUNCTION: 0x0055DDE0
void GraphicsStructures::ObjectNode::GetWorldTranslationXYZ(float *xyz)
{
    worldMatrix.GetTranslationDivW(xyz);
}

// FUNCTION: 0x0055DDF0
void GraphicsStructures::ObjectNode::GetWorldTranslation(float *pos4)
{
    pos4[0] = worldMatrix.m03;
    pos4[1] = worldMatrix.m13;
    pos4[2] = worldMatrix.m23;
    pos4[3] = worldMatrix.m33;
}

// FUNCTION: 0x0055DE20
void GraphicsStructures::ObjectNode::UpdateAndGetWorldTranslation(float *pos4)
{
    owner->UpdateTransforms(0);
    pos4[0] = worldMatrix.m03;
    pos4[1] = worldMatrix.m13;
    pos4[2] = worldMatrix.m23;
    pos4[3] = worldMatrix.m33;
}

// FUNCTION: 0x0055DE60
void GraphicsStructures::ObjectNode::CopyLocalTransformFrom(const ObjectNode *other)
{
    if (other != 0)
    {
        localRotation = other->localRotation;
        faceRotation = other->faceRotation;
        restTranslation.v = other->restTranslation.v;
        localScale.v = other->localScale.v;
        animationTranslation.simd = other->animationTranslation.simd;
        faceTranslation.simd = other->faceTranslation.simd;
        localTranslationSum.simd = other->localTranslationSum.simd;
        objectWorldMatrix = other->objectWorldMatrix;
        worldMatrix = other->worldMatrix;
        modelSpaceMatrix = other->modelSpaceMatrix;
    }
}

// FUNCTION: 0x0055DFB0
void GraphicsStructures::ObjectNode::GetWorldMatrix(void *matrix16)
{
    owner->EnsureTransformsUpdated();
    *static_cast<Math::Matrix4x4f *>(matrix16) = worldMatrix;
}

// FUNCTION: 0x0055E000
void GraphicsStructures::ObjectNode::SetFaceFXTransform(const float *rotation4, const float *translation4,
                                                        const float *scale4)
{
    faceRotation.x = rotation4[0];
    faceRotation.y = rotation4[1];
    faceRotation.z = rotation4[2];
    faceRotation.w = rotation4[3];
    faceTranslation.simd = *(const __m128 *)translation4;
}

// FUNCTION: 0x0055E040
void GraphicsStructures::ObjectNode::UpdateUmbraObjectBounds(Umbra::Object **umbraObjectRef)
{
    if (umbraObjectRef != 0 && boundSphere != 0)
    {
        Umbra::Object *obj = *umbraObjectRef;
        if (obj != 0)
        {
            obj->set(7, false);
            Math::Sphere *s = boundSphere;
            float scale = s->radius;
            if (scale > 0.0f)
            {
                float radii[4];
                radii[0] = scale;
                radii[1] = scale;
                radii[2] = scale;
                Math::Matrix4x4f transform;
                Math::Matrix4x4f::FromScale(&transform, radii);
                transform.m30 = s->center.x;
                transform.m31 = s->center.y;
                transform.m32 = s->center.z;
                Math::Matrix4x4f objectToCell = transform;
                obj->setObjectToCellMatrix(objectToCell.m);
                return;
            }
        }
    }
}

// FUNCTION: 0x0055E100
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNode::GetChild(unsigned int index)
{
    return children[index];
}

// FUNCTION: 0x0055E140
int GraphicsStructures::ObjectNode::GetChildCount()
{
    return children.size();
}

// FUNCTION: 0x0055E160
void GraphicsStructures::ObjectNode::ResetToRestPose()
{
    animationTranslation.simd = Vector3f::Zero().simd;
    faceTranslation.simd = Vector3f::Zero().simd;
    faceRotation = Quaternion(true);
    ObjectNodeBlueprint *const &restPose = blueprint;
    localRotation = restPose->GetRestRotation();
    unsigned count = children.size();
    for (unsigned i = 0; i < count; ++i)
        children[i]->ResetToRestPose();
}

// FUNCTION: 0x0055E280
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNode::FindNodeByName(const ECBase::ECString *name)
{
    if (name->size() == 0)
    {
        return 0;
    }
    if (GetName()->EqualsNoCase(*name))
    {
        return this;
    }
    unsigned count = children.size();
    for (unsigned i = 0; i < count; ++i)
    {
        ObjectNode *node = children[i]->FindNodeByName(name);
        if (node != 0)
            return node;
    }
    return 0;
}

// FUNCTION: 0x0055E310
void GraphicsStructures::ObjectNode::CreatePhysicsActors(Physics::PhysicsObject *physicsScene)
{
    int count = children.size();
    for (int i = 0; i < count; ++i)
    {
        children[i]->CreatePhysicsActors(physicsScene);
    }
    if (blueprint->physicsDescription != 0)
    {
        unsigned char flags = owner->GetFlags();
        bool flag = (flags & 0x40) > 0;
        Physics::PhysicsActor *actor = physicsScene->CreateActor(blueprint->physicsDescription, *GetName(), flag);
        SetPhysicsActor(actor);
    }
}

// FUNCTION: 0x0055E3D0
void GraphicsStructures::ObjectNode::AttachPhysicsActors(Physics::PhysicsObject *physicsScene)
{
    int count = children.size();
    for (int i = 0; i < count; ++i)
    {
        children[i]->AttachPhysicsActors(physicsScene);
    }
    Physics::RigidBodyPrototype *description = blueprint->physicsDescription;
    if (description)
    {
        Physics::PhysicsActor *actor = physicsScene->FindActorByLooseName(description->GetName());
        if (actor != 0)
        {
            SetPhysicsActor(actor);
            actor->SetUnk1C(static_cast<Physics::ISimulatableNode *>(this));
        }
    }
}

// FUNCTION: 0x0055E470
void GraphicsStructures::ObjectNode::DetachPhysicsActors(Physics::PhysicsObject *arg)
{
    int count = children.size();
    for (int i = 0; i < count; ++i)
    {
        children[i]->DetachPhysicsActors(arg);
    }
    if (physicsActor != 0)
    {
        physicsActor->ReleaseOwner(); // PhysicsActor slot 29
    }
}

// FUNCTION: 0x0055E4E0
void GraphicsStructures::ObjectNode::CollectResourceFootprint(Graphics::MemoryFootprintTally *visitor)
{
    const unsigned saved = visitor->flags;
    if (baked != 0)
    {
        visitor->flags = saved | 1;
    }
    if (drawBatch != 0)
    {
        drawBatch->CollectResourceFootprint(visitor);
    }
    if (blueprint != 0 && blueprint->drawBatch != 0)
    {
        blueprint->drawBatch->CollectResourceFootprint(visitor);
    }
    if (materialInstance != 0)
    {
        materialInstance->VisitResources(visitor);
    }
    visitor->flags = saved;
    for (unsigned i = 0; i < children.size(); ++i)
    {
        children[i]->CollectResourceFootprint(visitor);
    }
}

// FUNCTION: 0x0055E5B0
void GraphicsStructures::ObjectNode::GetMemoryFootprint(int *a, int *b)
{
    int ca, cb;
    *a = 0;
    *b = 0;
    {
        int count = children.size();
        for (int i = 0; i < count; ++i)
        {
            children[i]->GetMemoryFootprint(&ca, &cb);
            *a += ca;
            *b += cb;
        }
    }
    if (materialInstance != 0)
    {
        materialInstance->GetMemoryFootprint(&ca, &cb);
        *a += ca;
        *b += cb;
    }
    if (physicsActor != 0)
    {
        physicsActor->GetMemoryFootprint(&ca, &cb);
        *a += ca;
        *b += cb;
    }
    if (drawBatch != 0)
    {
        drawBatch->GetMemoryFootprint(&ca, &cb);
        *a += ca;
        *b += cb;
    }
}

// FUNCTION: 0x0055E6C0
void GraphicsStructures::ObjectNode::SetOwner(Object *o)
{
    owner = o;
    unsigned count = children.size();
    for (unsigned i = 0; i < count; ++i)
    {
        children[i]->SetOwner(o);
    }
}

// FUNCTION: 0x0055E730
void GraphicsStructures::ObjectNode::BakeWorldPlacement()
{
    Math::Point4f position;
    GetWorldTranslation(&position.x);
    const Math::Vector4f center = Math::FromHomogeneous(position);

    if (boundSphere != 0)
    {
        delete boundSphere;
        boundSphere = 0;
    }

    boundSphere = new Math::Sphere(center);

    int count = children.size();
    for (int i = 0; i < count; ++i)
    {
        children[i]->BakeWorldPlacement();
    }

    baked = 1;
    owner->modelName = g_emptyString;
}

// FUNCTION: 0x0055E860
void GraphicsStructures::ObjectNode::AttachToObject()
{
    blueprint->AttachToObject(owner, this);
    for (unsigned int i = 0; i < children.InlineSize(); ++i)
    {
        children[i]->AttachToObject();
    }
}

// FUNCTION: 0x0055E8D0
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNode::FindDescendant(const ECBase::ECString *name)
{
    return FindNodeByName(name);
}

// FUNCTION: 0x0055E8E0
Physics::ISimulatableNode *GraphicsStructures::ObjectNode::FindSimulatableNodeByName(const ECBase::ECString *name)
{
    return FindNodeByName(name);
}

// FUNCTION: 0x0055E900
void GraphicsStructures::ObjectNode::SetRoom(IRoomLayout *room)
{
    int id = -1;
    if (room != 0)
    {
        id = room->roomId;
    }
    roomId = id;
    ObjectNode **begin;
    ObjectNode **end;
    children.GetRange(&begin, &end);
    for (ObjectNode **p = begin; p != end; ++p)
    {
        (*p)->SetRoom(room);
    }
}

// FUNCTION: 0x0055E950
void GraphicsStructures::ObjectNode::UpdateBindPose(Math::Matrix4x4f *parentMatrix)
{
    Math::Matrix4x4f local;
    Math::Matrix4x4f bindPose;
    Math::Matrix4x4f::FromQuaternionTranslation(local.m, &localRotation.x, &restTranslation.x);
    Math::Matrix4x4f::Multiply(&bindPose, parentMatrix, &local);
    ObjectNode **begin;
    ObjectNode **end;
    children.GetRange(&begin, &end);
    for (ObjectNode **p = begin; p != end; ++p)
    {
        (*p)->UpdateBindPose(&bindPose);
    }
}

// FUNCTION: 0x0055E9D0
void GraphicsStructures::ObjectNode::UpdateWorldTransform(Math::Matrix4x4f *parentWorld, Math::Matrix4x4f *objectWorld,
                                                          Math::Matrix4x4f *inverseObjectWorld)
{
    float inverseScale = 1.0f;
    const int physicsMode = physicsActor != 0 ? physicsActor->GetMode() : -1;
    Math::Matrix4x4f nodePose, temp, rotationTranslation;

    if (physicsMode == 0)
    {
        if (dirty)
        {
            dirty = false;
            Math::Matrix4x4f pose;
            worldMatrix = *physicsActor->GetGlobalPose(&pose);
            modelSpaceMatrix = *Math::Matrix4x4f::Multiply(&pose, inverseObjectWorld, &worldMatrix);
        }
    }
    else
    {
        Math::Matrix4x4f scale;
        inverseScale = 1.0f / owner->GetScale();
        localTranslationSum.simd =
            _mm_add_ps(_mm_add_ps(animationTranslation.simd, restTranslation.v), faceTranslation.simd);
        Quaternion faceProduct;
        Math::Matrix4x4f::FromQuaternionTranslation(rotationTranslation.m,
                                                    &Quaternion::Multiply(&faceProduct, faceRotation, localRotation)->x,
                                                    &localTranslationSum.x);
        Math::Matrix4x4f::FromScale(&scale, &localScale.x);
        nodePose = *Math::Matrix4x4f::Multiply(&temp, parentWorld, &rotationTranslation);
        worldMatrix = *Math::Matrix4x4f::Multiply(&temp, &nodePose, &scale);
        modelSpaceMatrix = *Math::Matrix4x4f::Multiply(&temp, inverseObjectWorld, &worldMatrix);
    }

    objectWorldMatrix = *objectWorld;
    if (physicsMode == 1)
    {
        nodePose.m00 *= inverseScale;
        nodePose.m01 *= inverseScale;
        nodePose.m02 *= inverseScale;
        nodePose.m10 *= inverseScale;
        nodePose.m11 *= inverseScale;
        nodePose.m12 *= inverseScale;
        nodePose.m20 *= inverseScale;
        nodePose.m21 *= inverseScale;
        nodePose.m22 *= inverseScale;
        physicsActor->SetGlobalPose(nodePose.m);
    }

    ObjectNode **begin;
    ObjectNode **end;
    children.GetRange(&begin, &end);
    for (ObjectNode **it = begin; it != end; ++it)
    {
        (*it)->UpdateWorldTransform(&worldMatrix, objectWorld, inverseObjectWorld);
    }
}

// FUNCTION: 0x0055EC80
bool GraphicsStructures::ObjectNode::ApplyMorph(Morph *morph, bool highLod, int mode)
{
    Math::Vector4f &translation = restTranslation;
    translation.v = blueprint->translation.v;
    ObjectNodeBlueprint *const restPose = blueprint;
    localRotation = restPose->rotation;

    Morph::NodeInfo *nodeInfo = morph->nodes.Find(*restPose->GetAddress_0xC0());
    if (mode < 0)
        return true;
    if (mode > 1)
        return true;

    Math::Vector4f offset;
    offset.CopyXYZ(&nodeInfo->translation);
    translation.v = _mm_add_ps(translation.v, offset.v);
    return true;
}

// FUNCTION: 0x0055ED20
GraphicsStructures::ObjectNode::ObjectNode(Object *owner, ObjectNodeBlueprint *blueprint)
    : children(0), localRotation(0.0f, 0.0f, 0.0f, 1.0f), faceRotation(0.0f, 0.0f, 0.0f, 1.0f),
      restTranslation(0.0f, 0.0f, 0.0f), localScale(0.0f, 0.0f, 0.0f), animationTranslation(Vector3f::Zero()),
      faceTranslation(Vector3f::Zero()), materialInstance(0), owner(owner), instanceCount(1), physicsActor(0), dirty(0),
      boundSphere(0), roomId(-1), drawBatch(0), parent(0), blueprint(blueprint), baked(0)
{
    worldMatrix = *Math::Matrix4x4f::GetIdentity();
}

// FUNCTION: 0x0055EF20
GraphicsStructures::ObjectNode::~ObjectNode()
{
    if (materialInstance != 0)
    {
        delete materialInstance;
    }
    materialInstance = 0;
    Graphics::GraphicsDriver *driver = Graphics::GetSubmitDriver();
    if (drawBatch != 0)
    {
        driver->DestroyBatch(drawBatch);
        drawBatch = 0;
    }
    unsigned count = children.size();
    ObjectNode *const *first = children.GetData();
    for (unsigned i = 0; i < count; ++i)
    {
        first[i]->~ObjectNode();
    }
    children.Clear(false);
    if (boundSphere != 0)
    {
        delete boundSphere;
        boundSphere = 0;
    }
}

// FUNCTION: 0x0055F060
void GraphicsStructures::ObjectNode::AddChild(ObjectNode *child)
{
    children.push_back(child);
    child->parent = this;
}

// FUNCTION: 0x0055F080
ECBase::ECDynArray<Math::VectorUA4f> *GraphicsStructures::ObjectNode::GetOrCreateVector4ArrayParameter(
    const ECBase::ECString &name)
{
    if (!materialInstance)
        return 0;

    if (!materialInstance->GetVector4ArrayParameter(&name))
    {
        ECBase::ECDynArray<Math::Float4> values(0);
        values.push_back(*Math::Float4::Zero());
        materialInstance->SetVector4ArrayParameter(
            &name, reinterpret_cast<ECBase::ECDynArray<Math::VectorUA4f> *>(&values), false);
    }
    return materialInstance->GetVector4ArrayParameter(&name);
}

// FUNCTION: 0x0055F140
void GraphicsStructures::ObjectNode::CollectAttachmentEmitters(std::vector<ObjectNode *> *outNodes)
{
    for (unsigned i = 0; i < children.size(); ++i)
    {
        ObjectNode *node = children[i];
        int kind = node->GetKind();
        if ((kind == 6 || kind == 7 || kind == 0x13 || kind == 0x14) &&
            (static_cast<ObjectNodeEmitter *>(node)->emitterBlueprint->flags130 & 2) != 0)
        {
            outNodes->push_back(node);
        }
        node->CollectAttachmentEmitters(outNodes);
    }
}
