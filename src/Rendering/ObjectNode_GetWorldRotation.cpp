// The original translation unit of the object 0x0055D760..0x0055F1E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "IRoomLayout.h"
#include "Math/Vector3f.h"
#include "Graphics/GraphicsDriver.h"
#include "Math/VectorUA4f.h"
#include <vector>
#include <string>
#include "GraphicsStructures/ObjectNode.h"
#include "Physics/PhysicsObject.h"
#include "Physics/RigidBodyPrototype.h"
#include "Quaternion.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/Morph.h"

template <>
__declspec(noinline) void std::vector<GraphicsStructures::ObjectNode *>::push_back(
    GraphicsStructures::ObjectNode *const &);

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
    Object *const o = owner;
    __assume(o != 0);
    static_cast<Graphics::IRenderable *>(o)->UpdateTransforms(0);
    worldMatrix.ToQuaternion(quat4, owner->GetScale());
}

// FUNCTION: 0x0055DB50
bool GraphicsStructures::ObjectNode::EnsureTransformsUpdated()
{
    Object *const object = owner;
    __assume(object != 0);
    return static_cast<Graphics::IRenderable *>(object)->UpdateTransforms(0);
}

// FUNCTION: 0x0055DB70
void GraphicsStructures::ObjectNode::MarkPhysicsMoved()
{
    owner->placeChanged = true;
    owner->transformsPending = true;
    dirty = true;
}

// FUNCTION: 0x0055DBA0
void GraphicsStructures::ObjectNode::SetPhysicsActor(void *actor)
{
    if (physicsActor != 0)
    {
        owner->ReleaseNodePhysicsActor(physicsActor);
        physicsActor = (Physics::PhysicsActor *)actor;
        return;
    }
    physicsActor = (Physics::PhysicsActor *)actor;
}

// FUNCTION: 0x0055DBE0
void *GraphicsStructures::ObjectNode::GetExportValue(int tag, unsigned char *outOwnerValue)
{
    void *result = 0;
    unsigned char flag = 0;
    switch (tag)
    {
    case 0:
        result = &this->localRotation;
        break;
    case 1:
        result = &this->animationTranslation;
        break;
    case 0x1b:
        result = &this->localScale;
        break;
    case 4:
        result = (char *)owner + 0x120;
        flag = 1;
        break;
    case 5:
        result = (char *)owner + 0x100;
        flag = 1;
        break;
    case 0x1a:
        result = (char *)owner + 0x5c;
        flag = 1;
        break;
    case 2:
        result = (char *)owner + 0x140;
        flag = 1;
        break;
    case 3:
        result = (char *)owner + 0x150;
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
    __m128 *src = (__m128 *)blueprint->GetAddress_0x40();
    __m128 *dst = (__m128 *)bind16;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    src = (__m128 *)blueprint->GetAddress_0x80();
    dst = (__m128 *)inverseBind16;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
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
    Object *const o = owner;
    __assume(o != 0);
    static_cast<Graphics::IRenderable *>(o)->UpdateTransforms(0);
    pos4[0] = worldMatrix.m03;
    pos4[1] = worldMatrix.m13;
    pos4[2] = worldMatrix.m23;
    pos4[3] = worldMatrix.m33;
}

// FUNCTION: 0x0055DE60
void GraphicsStructures::ObjectNode::CopyLocalTransformFrom(const void *other)
{
    if (other != 0)
    {
        const char *s = (const char *)other;
        char *d = (char *)this;
        *(float *)(d + 0xe0) = *(const float *)(s + 0xe0);
        *(float *)(d + 0xe4) = *(const float *)(s + 0xe4);
        *(float *)(d + 0xe8) = *(const float *)(s + 0xe8);
        *(float *)(d + 0xec) = *(const float *)(s + 0xec);
        *(float *)(d + 0xf0) = *(const float *)(s + 0xf0);
        *(float *)(d + 0xf4) = *(const float *)(s + 0xf4);
        *(float *)(d + 0xf8) = *(const float *)(s + 0xf8);
        *(float *)(d + 0xfc) = *(const float *)(s + 0xfc);
        *(__m128 *)(d + 0x100) = *(const __m128 *)(s + 0x100);
        *(__m128 *)(d + 0x110) = *(const __m128 *)(s + 0x110);
        *(__m128 *)(d + 0x120) = *(const __m128 *)(s + 0x120);
        *(__m128 *)(d + 0x130) = *(const __m128 *)(s + 0x130);
        *(__m128 *)(d + 0x140) = *(const __m128 *)(s + 0x140);
        *(__m128 *)(d + 0x20) = *(const __m128 *)(s + 0x20);
        *(__m128 *)(d + 0x30) = *(const __m128 *)(s + 0x30);
        *(__m128 *)(d + 0x40) = *(const __m128 *)(s + 0x40);
        *(__m128 *)(d + 0x50) = *(const __m128 *)(s + 0x50);
        *(__m128 *)(d + 0x60) = *(const __m128 *)(s + 0x60);
        *(__m128 *)(d + 0x70) = *(const __m128 *)(s + 0x70);
        *(__m128 *)(d + 0x80) = *(const __m128 *)(s + 0x80);
        *(__m128 *)(d + 0x90) = *(const __m128 *)(s + 0x90);
        *(__m128 *)(d + 0xa0) = *(const __m128 *)(s + 0xa0);
        *(__m128 *)(d + 0xb0) = *(const __m128 *)(s + 0xb0);
        *(__m128 *)(d + 0xc0) = *(const __m128 *)(s + 0xc0);
        *(__m128 *)(d + 0xd0) = *(const __m128 *)(s + 0xd0);
    }
}

// FUNCTION: 0x0055DFB0
void GraphicsStructures::ObjectNode::GetWorldMatrix(void *outMatrix)
{
    float *matrix16 = static_cast<float *>(outMatrix);
    owner->EnsureTransformsUpdated();
    __m128 *src = (__m128 *)((char *)this + 0x60);
    __m128 *out = (__m128 *)matrix16;
    out[0] = src[0];
    out[1] = src[1];
    out[2] = src[2];
    out[3] = src[3];
}

// FUNCTION: 0x0055E000
void GraphicsStructures::ObjectNode::SetFaceFXTransform(const float *rotation4, const float *translation4, int unused)
{
    faceRotation.x = rotation4[0];
    faceRotation.y = rotation4[1];
    faceRotation.z = rotation4[2];
    faceRotation.w = rotation4[3];
    *(__m128 *)&faceTranslation = *(const __m128 *)translation4;
}

// FUNCTION: 0x0055E040
void GraphicsStructures::ObjectNode::UpdateUmbraObjectBounds(void **umbraObjectRef)
{
    if (umbraObjectRef != 0 && boundSphere != 0)
    {
        Umbra::Object *obj = (Umbra::Object *)*umbraObjectRef;
        if (obj != 0)
        {
            obj->set(7, false);
            Math::Sphere *s = boundSphere;
            float scale = s->radius;
            if (scale > 0.0f)
            {
                float sv[4];
                sv[0] = scale;
                sv[1] = scale;
                sv[2] = scale;
                Math::Matrix4x4f local90;
                Math::Matrix4x4f::FromScale(local90.m, sv);
                local90.m[12] = s->center.x;
                local90.m[13] = s->center.y;
                local90.m[14] = s->center.z;
                Math::Matrix4x4f local50 = local90;
                obj->setObjectToCellMatrix(local50.m);
                return;
            }
        }
    }
}

// FUNCTION: 0x0055E100
void *GraphicsStructures::ObjectNode::GetChild(unsigned int index)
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
    *(__m128 *)&animationTranslation = *(const __m128 *)&reinterpret_cast<const Vector3 &>(Vector3f::Zero());
    *(__m128 *)&faceTranslation = *(const __m128 *)&reinterpret_cast<const Vector3 &>(Vector3f::Zero());
    Math::VectorUA4f *local = &Math::VectorUA4f(true);
    faceRotation.x = local->x;
    faceRotation.y = local->y;
    faceRotation.z = local->z;
    faceRotation.w = local->w;
    float *q = blueprint->GetRestRotation();
    localRotation.x = q[0];
    localRotation.y = q[1];
    localRotation.z = q[2];
    localRotation.w = q[3];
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
    if (GetName()->EqualsNoCase(*(ECBase::ECString *)name))
    {
        return this;
    }
    unsigned count = children.size();
    unsigned i = 0;
    if (count > 0)
    {
        do
        {
            ObjectNode *r = children[i]->FindNodeByName(name);
            if (r != 0)
            {
                return r;
            }
            ++i;
        } while (i < count);
    }
    return 0;
}

// FUNCTION: 0x0055E310
void GraphicsStructures::ObjectNode::CreatePhysicsActors(void *physicsScene)
{
    int count = children.size();
    for (int i = 0; i < count; ++i)
    {
        ObjectNode **slot = &children[i];
        (*slot)->CreatePhysicsActors(physicsScene);
    }
    if (blueprint->physicsDescription != 0)
    {
        unsigned char flags = ((OwnerSub *)((char *)owner + 8))->GetFlags();
        Physics::PhysicsObject *scene = (Physics::PhysicsObject *)physicsScene;
        bool flag = (flags & 0x40) > 0;
        void *actor = scene->CreateActor((Physics::RigidBodyPrototype *)blueprint->physicsDescription,
                                         *GetName(), flag);
        SetPhysicsActor(actor);
    }
}

// FUNCTION: 0x0055E3D0
void GraphicsStructures::ObjectNode::AttachPhysicsActors(void *physicsScene)
{
    int count = children.size();
    for (int i = 0; i < count; ++i)
    {
        ObjectNode **elem;
        elem = &children[i];
        (*elem)->AttachPhysicsActors(physicsScene);
    }
    PhysicsDescription *description = blueprint->physicsDescription;
    if (description)
    {
        void *actor =
            ((Physics::PhysicsObject *)physicsScene)
                ->FindActorByLooseName(reinterpret_cast<Physics::RigidBodyPrototype *>(description)->GetName());
        if (actor != 0)
        {
            SetPhysicsActor(actor);
            ((Physics::PhysicsActor *)actor)->SetUnk1C(static_cast<Physics::ISimulatableNode *>(this));
        }
    }
}

// FUNCTION: 0x0055E470
void GraphicsStructures::ObjectNode::DetachPhysicsActors(void *arg)
{
    int count = children.size();
    for (int i = 0; i < count; ++i)
    {
        ObjectNode **p;
        p = &children[i];
        (*p)->DetachPhysicsActors(arg);
    }
    if (physicsActor != 0)
    {
        physicsActor->ReleaseOwner(); // PhysicsActor slot 29
    }
}

// FUNCTION: 0x0055E4E0
void GraphicsStructures::ObjectNode::CollectResourceFootprint(void *visitor)
{
    Visitor *v = (Visitor *)visitor;
    unsigned saved = v->flags;
    if (baked != 0)
    {
        v->flags = saved | 1;
    }
    if (drawBatch != 0)
    {
        ((VSlots *)drawBatch)->vf38(visitor);
    }
    if (blueprint != 0 && blueprint->drawBatch != 0)
    {
        ((VSlots *)blueprint->drawBatch)->vf38(visitor);
    }
    if (materialInstance != 0)
    {
        ((VSlots *)materialInstance)->vf0C(visitor);
    }
    v->flags = saved;
    for (unsigned i = 0; i < children.size(); ++i)
    {
        ((VSlots *)children[i])->vf70(visitor);
    }
}

// FUNCTION: 0x0055E5B0
void GraphicsStructures::ObjectNode::GetMemoryFootprint(int *a, int *b)
{
    int ca, cb;
    *a = 0;
    *b = 0;
    {
        int count = (int)children.size();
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
    unsigned i = 0;
    if (i < count)
    {
        do
        {
            children[i]->SetOwner(o);
            ++i;
        } while (i < count);
    }
}

// FUNCTION: 0x0055E730
void GraphicsStructures::ObjectNode::BakeWorldPlacement()
{
    ObjectNode *__restrict self = this;
    float inv;
    Math::Vector4f p;
    Math::Vector4f c;
    p.x = 0.0f;
    p.y = 0.0f;
    p.z = 0.0f;
    p.w = 1.0f;
    self->GetWorldTranslation((float *)&p);

    inv = (p.w != 0.0f) ? 1.0f / p.w : 1.0f;
    c.x = inv * p.x;
    c.y = (volatile float &)p.y * inv;
    c.z = inv * p.z;
    c.w = 0.0f;

    if (self->boundSphere != 0)
    {
        delete self->boundSphere;
        self->boundSphere = 0;
    }

    Math::Sphere *mem = (Math::Sphere *)::operator new(0x30);
    if (mem != 0)
    {
        mem->Math::Sphere::Sphere(c);
    }
    else
    {
        mem = 0;
    }
    self->boundSphere = mem;

    int count = children.size();
    for (int i = 0; i < count; ++i)
    {
        ObjectNode **slot = &children[i];
        (*slot)->BakeWorldPlacement();
    }

    self->baked = 1;
    self->owner->modelName = g_emptyString;
}

// From
// src/Rendering/0x0055E860_GraphicsStructures_ObjectNode_AttachToObject.cpp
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
void *GraphicsStructures::ObjectNode::FindSimulatableNodeByName(const ECBase::ECString *name)
{
    void *node = FindNodeByName(name);
    if (node != 0)
    {
        return (char *)node + 4;
    }
    return 0;
}

// FUNCTION: 0x0055E900
void GraphicsStructures::ObjectNode::SetRoom(void *room)
{
    int id = -1;
    if (room != 0)
    {
        id = ((IRoomLayout *)room)->roomId;
    }
    roomId = id;
    ObjectNode **begin;
    ObjectNode **end;
    children.GetRange(&begin, &end);
    ObjectNode **p = begin;
    ObjectNode **e = end;
    for (; p != e; ++p)
    {
        (*p)->SetRoom(room);
    }
}

// FUNCTION: 0x0055E950
void GraphicsStructures::ObjectNode::UpdateBindPose(void *parentMatrix)
{
    Math::Matrix4x4f local90;
    Math::Matrix4x4f local50;
    Math::Matrix4x4f::FromQuaternionTranslation(local90.m, &localRotation.x, &restTranslation.x);
    Math::Matrix4x4f::Multiply(&local50, (Math::Matrix4x4f *)parentMatrix, &local90);
    void *begin;
    void *end;
    children.GetRange((ObjectNode ***)&begin, (ObjectNode ***)&end);
    ObjectNode **p = (ObjectNode **)begin;
    ObjectNode **e = (ObjectNode **)end;
    while (p != e)
    {
        (*p)->UpdateBindPose(&local50);
        ++p;
    }
}

// FUNCTION: 0x0055E9D0
void GraphicsStructures::ObjectNode::UpdateWorldTransform(void *a1, void *a2, void *a3)
{
    Math::Matrix4x4f *pm;
    float inv = 1.0f;
    int status;
    Math::Matrix4x4f local, scaleM, tmpA, rotM;

    if (physicsActor != 0)
    {
        typedef int(__thiscall * GetStatus)(void *);
        status = ((GetStatus)(*(void ***)physicsActor)[13])(physicsActor);
        if (status == 0)
        {
            if (dirty != 0)
            {
                dirty = 0;
                typedef Math::Matrix4x4f *(__thiscall * GetMatrix)(void *, Math::Matrix4x4f *);
                pm = ((GetMatrix)(*(void ***)physicsActor)[2])(physicsActor, &scaleM);
                worldMatrix = *pm;
                pm = Math::Matrix4x4f::Multiply(&scaleM, (Math::Matrix4x4f *)a3, &worldMatrix);
                CopyMatrix(&modelSpaceMatrix, pm);
            }
            goto copyA2;
        }
    }
    else
    {
        status = -1;
    }

    typedef float(__thiscall * GetScale)(void *);
    inv = 1.0f / ((GetScale)(*(void ***)owner)[56])(owner);
    _mm_store_ps(&localTranslationSum.x,
                 _mm_add_ps(_mm_add_ps(_mm_load_ps(&animationTranslation.x), _mm_load_ps(&restTranslation.x)),
                            _mm_load_ps(&faceTranslation.x)));
    {
        Quaternion faceProduct;
        Math::Matrix4x4f::FromQuaternionTranslation(
            rotM.m,
            (float *)Quaternion::Multiply(&faceProduct, *(Quaternion *)&faceRotation, *(Quaternion *)&localRotation),
            &localTranslationSum.x);
    }
    Math::Matrix4x4f::FromScale(scaleM.m, &localScale.x);
    pm = Math::Matrix4x4f::Multiply(&tmpA, (Math::Matrix4x4f *)a1, &rotM);
    CopyMatrix(&local, pm);
    pm = Math::Matrix4x4f::Multiply(&tmpA, &local, &scaleM);
    worldMatrix = *pm;
    pm = Math::Matrix4x4f::Multiply(&tmpA, (Math::Matrix4x4f *)a3, &worldMatrix);

storeModel:
    CopyMatrix(&modelSpaceMatrix, pm);

copyA2:
    CopyMatrix(&objectWorldMatrix, (Math::Matrix4x4f *)a2);
    if (status == 1)
    {
        float *m = &local.m00;
        m[0] *= inv;
        m[1] *= inv;
        m[2] *= inv;
        m[4] *= inv;
        m[5] *= inv;
        m[6] *= inv;
        m[8] *= inv;
        m[9] *= inv;
        m[10] *= inv;
        typedef void(__thiscall * SetMatrix)(void *, float *);
        ((SetMatrix)(*(void ***)physicsActor)[3])(physicsActor, m);
    }
    {
        ObjectNode **begin;
        ObjectNode **end;
        children.GetRange(&begin, &end);
        if (begin != end)
        {
            void **it = (void **)begin;
            do
            {
                ((ObjectNode *)*it)->UpdateWorldTransform(&worldMatrix, a2, a3);
                it = it + 1;
            } while (it != (void **)end);
        }
    }
}

// FUNCTION: 0x0055EC80
bool GraphicsStructures::ObjectNode::ApplyMorph(void *morph, bool highLod, int mode)
{
    ObjectNodeBlueprint *volatile *vbp = (ObjectNodeBlueprint *volatile *)&blueprint;
    *(__m128 *)&restTranslation = (*vbp)->translation.v;
    ObjectNodeBlueprint *bq = *vbp;
    localRotation.x = bq->rotation.x;
    localRotation.y = bq->rotation.y;
    localRotation.z = bq->rotation.z;
    localRotation.w = bq->rotation.w;

    void *p = bq->GetAddress_0xC0();
    Morph::NodeInfo *nodeInfo = ((Morph *)morph)->nodes.FindOrDefault(*(const ECBase::ECString *)p);

    int m = mode;
    if (m < 0)
    {
        return true;
    }
    if (m > 1)
    {
        return true;
    }
    __declspec(align(16)) MorphTmp tmp;
    ((Vector3 *)&tmp)->CopyXYZ(&nodeInfo->translation);
    *(__m128 *)&restTranslation = _mm_add_ps(*(__m128 *)&restTranslation, *(__m128 *)&tmp);
    return true;
}

// FUNCTION: 0x0055ED20
GraphicsStructures::ObjectNode::ObjectNode(Object *owner, ObjectNodeBlueprint *blueprint)
    : children(0), localRotation(0.0f, 0.0f, 0.0f, 1.0f), faceRotation(0.0f, 0.0f, 0.0f, 1.0f),
      restTranslation(0.0f, 0.0f, 0.0f), localScale(0.0f, 0.0f, 0.0f),
      animationTranslation(reinterpret_cast<const Vector3 &>(Vector3f::Zero())),
      faceTranslation(reinterpret_cast<const Vector3 &>(Vector3f::Zero())), materialInstance(0), owner(owner),
      instanceCount(1), physicsActor(0), dirty(0), boundSphere(0), roomId(-1), drawBatch(0), parent(0),
      blueprint(blueprint), baked(0)
{
    const Math::Matrix4x4f &id = *(const Math::Matrix4x4f *)Math::Matrix4x4f::GetIdentity();
    worldMatrix.row[0] = id.row[0];
    worldMatrix.row[1] = id.row[1];
    worldMatrix.row[2] = id.row[2];
    worldMatrix.row[3] = id.row[3];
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
    ObjectNode **first = const_cast<ObjectNode **>(children.GetData());
    for (unsigned i = 0; i < count; ++i)
    {
        first[i]->~ObjectNode();
    }
    ((ECBase::ECDynArray<ObjectNode *> *)&children)->Clear(false);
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
        materialInstance->SetVector4ArrayParameter(&name, reinterpret_cast<ECBase::ECDynArray<Math::VectorUA4f> *>(&values),
                                                   false);
    }
    return materialInstance->GetVector4ArrayParameter(&name);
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
