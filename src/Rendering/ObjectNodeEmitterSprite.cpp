#include "GraphicsStructures/ObjectNodeEmitterSprite.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/PhysicsSpriteParticle.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/ICamera.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Animation/AnimationManager.h"
#include "Physics/PhysicsActor.h"
#include "Math/Vector3f.h"
#include "dao_x87.h"
#include <stdlib.h>
#include "GraphicsStructures/ObjectNodeEmitterSprite.h"
#include "GraphicsStructures/Object.h"
#include <d3d9.h>
#include "GraphicsStructures/VertexElement.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/ParticleVertexPool.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/GraphicsDriver.h"
#include "Physics/IPhysicsScene.h"
#include "D3DDriver/D3DBatch.h"
#include <intrin.h>
#include "GraphicsStructures/PhysicsSpriteParticle.h"
#include "GraphicsStructures/SplatObject.h"
#include "GraphicsStructures/SplatObjectVertexPool.h"
#include "Graphics/ISceneInstance.h"

// no header yet for the D3DDriver free functions (0x008699E0)
namespace D3DDriver
{
unsigned int GetVertexElementTypeSize(int type);
}

namespace GraphicsStructures
{
unsigned ParticleRandomSeedSpawn;
}

extern GraphicsStructures::ParticleVertexPool *g_particleStandardVertexPool;
extern GraphicsStructures::ParticleVertexPool *g_particleTangentVertexPool;

template <> inline ECBase::ECDynArray<D3DDriver::VertexStreamBinding>::~ECDynArray()
{
}
template __declspec(noinline) __declspec(nothrow) void std::vector<D3DDriver::VertexStreamBinding>::_Tidy();

// FUNCTION: 0x00550030
template <> int GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::GetKind()
{
    return 6;
}

// FUNCTION: 0x008CC510
template <> int GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::GetKind()
{
    return 7;
}

template <class T> void GraphicsStructures::ObjectNodeEmitterSprite<T>::UpdateWorldTransform(void *a, void *b, void *c)
{
    ObjectNode::UpdateWorldTransform(a, b, c);
}

template <class T> void GraphicsStructures::ObjectNodeEmitterSprite<T>::GetMemoryFootprint(int *a, int *b)
{
    int *pb = b;
    int *pa = a;
    *pa = 0;
    *pb = 0;
    *pa = *pa + 0x520;
    ObjectNode::GetMemoryFootprint((int *)&a, (int *)&b);
    *pa = *pa + (unsigned int)a;
    *pb = *pb + (unsigned int)b;
}

// FUNCTION: 0x005500C0
template <class T> __declspec(noinline) int GraphicsStructures::ObjectNodeEmitterSprite<T>::GetVertexStride()
{
    int stride = 0;
    switch (unk510)
    {
    case 0:
        stride = 0x20;
        break;
    case 1:
        stride = 0x44;
        break;
    }
    return stride;
}

template <class T> void GraphicsStructures::ObjectNodeEmitterSprite<T>::Render(void *context)
{
    unsigned flags = owner->GetFlags();
    if (flags & 0x20)
    {
        SubmitSplats(context);
        float zero = 0.0f;
        if (!(opacity <= zero))
        {
            unsigned n = GetParticleCount();
            if (n > 0 && unk50C == 1)
            {
                unk50C = 0;
                materialInstance->Render(GetDrawBatch(), context, reinterpret_cast<void *>(1));
            }
        }
    }
}

template <class T> bool GraphicsStructures::ObjectNodeEmitterSprite<T>::GetVertexDeclaration(VertexElement *e)
{
    e[0].stream = 0;
    e[0].type = D3DDECLTYPE_FLOAT3;
    e[0].usage = D3DDECLUSAGE_POSITION;
    e[0].usageIndex = 0;
    e[0].method = 0;
    e[1].stream = 0;
    e[1].type = D3DDECLTYPE_FLOAT4;
    e[1].usage = D3DDECLUSAGE_TEXCOORD;
    e[1].usageIndex = 0;
    e[1].method = 0;
    e[2].stream = 0;
    e[2].type = D3DDECLTYPE_D3DCOLOR;
    e[2].usage = D3DDECLUSAGE_COLOR;
    e[2].usageIndex = 0;
    e[2].method = 0;
    unsigned count;
    if (unk510 == 0)
    {
        e[3].stream = -1;
        count = 4;
    }
    else
    {
        e[3].stream = 0;
        e[3].type = D3DDECLTYPE_FLOAT3;
        e[3].usage = D3DDECLUSAGE_NORMAL;
        e[3].usageIndex = 0;
        e[3].method = 0;
        e[4].stream = 0;
        e[4].type = D3DDECLTYPE_FLOAT3;
        e[4].usage = D3DDECLUSAGE_BINORMAL;
        e[4].usageIndex = 0;
        e[4].method = 0;
        e[5].stream = 0;
        e[5].type = D3DDECLTYPE_FLOAT3;
        e[5].usage = D3DDECLUSAGE_TANGENT;
        e[5].usageIndex = 0;
        e[5].method = 0;
        e[6].stream = -1;
        count = 7;
    }
    unsigned i = 0;
    unsigned bound = count - 1;
    if (bound > 0)
    {
        do
        {
            int off;
            if (i == 0)
                off = 0;
            else
                off = D3DDriver::GetVertexElementTypeSize(e[i - 1].type) + e[i - 1].offset;
            e[i].offset = off;
            ++i;
        } while (i < bound);
    }
    return true;
}

template <class T> void GraphicsStructures::ObjectNodeEmitterSprite<T>::Fill()
{
    unk50C = false;
    FillSplats();
    float zero = 0.0f;
    if (opacity > zero)
    {
        if (unk510 == 0)
        {
            FillQuadsStandardVertex();
            return;
        }
        if (unk510 == 1)
        {
            FillQuadsTangentVertex();
            return;
        }
    }
}

// FUNCTION: 0x00550310
template <>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::UnregisterPhysics(
    void *physicsWorld)
{
    if (emitterBlueprint->flags130 & 1)
    {
        static_cast<Physics::IPhysicsScene *>(physicsWorld)->ReleaseMaterialAndPrototype(&text);
        unsigned int count = 0;
        unsigned int n = GetParticleCount();
        if (n > 0)
        {
            do
            {
                ++count;
                n = GetParticleCount();
            } while (count < n);
        }
    }
}

// FUNCTION: 0x00550300
template <> unsigned GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::GetParticleCount()
{
    return particles.size;
}

// folded with 0x00550300 in the exe
template <>
unsigned GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::GetParticleCount()
{
    return particles.size;
}

// FUNCTION: 0x00550490
template <>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::UnregisterPhysics(
    void *physicsWorld)
{
    if (emitterBlueprint->flags130 & 1)
    {
        static_cast<Physics::IPhysicsScene *>(physicsWorld)->ReleaseMaterialAndPrototype(&text);
        for (unsigned int i = 0; i < GetParticleCount(); ++i)
            particles[i].ReleasePhysicsActor();
    }
}

// FUNCTION: 0x00550780
template <> GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::~ObjectNodeEmitterSprite()
{
    ReleaseDrawBatch();
}

// FUNCTION: 0x00551370
template <>
GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::~ObjectNodeEmitterSprite()
{
    ReleaseDrawBatch();
}

// FUNCTION: 0x005521E0
template <>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::RemoveParticleSwapLast(
    unsigned int index, Array<PhysicsSpriteParticle> *array)
{
    int count = array->size;
    (*array)[index].ReleasePhysicsActor();
    unsigned int last = count - 1;
    if (index != last)
    {
        PhysicsSpriteParticle *src = &(*array)[last];
        PhysicsSpriteParticle *dst = &(*array)[index];
        *dst = *src;
        PhysicsSpriteParticle *tail = &(*array)[last];
        tail->physicsScene = 0;
        tail->actor = 0;
    }
    (*array)[index].RebindActorUserData();
    array->SetSize(last);
}

template <class T> void GraphicsStructures::ObjectNodeEmitterSprite<T>::BakeWorldPlacement()
{
    float inv;
    Math::Vector4f c;
    Math::Vector4f p;
    float zero = 0.0f;
    p.x = zero;
    p.y = zero;
    p.z = zero;
    p.w = 1.0f;
    GetWorldTranslation((float *)&p);
    if (p.w != 0.0f)
    {
        inv = 1.0f / p.w;
    }
    else
    {
        inv = 1.0f;
    }
    c.x = inv * p.x;
    c.y = (volatile float &)p.y * inv;
    c.z = inv * p.z;
    previousWorldPosition.v = c.v;
    worldPosition.v = c.v;
    int count = children.InlineSize();
    for (int i = 0; i < count; ++i)
    {
        children[i]->BakeWorldPlacement();
    }
    baked = true;
}

// FUNCTION: 0x00552340
template <>
GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::ObjectNodeEmitterSprite(
    Object *owner, ObjectNodeBlueprint *blueprint)
    : ObjectNodeEmitter(owner, blueprint), particles(0x100)
{
    unk50C = false;
    unk510 = 0;
}

// FUNCTION: 0x005523E0
template <>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::UpdateParticles(
    void *updateContext, float dt)
{
    UpdateSplats(dt);
    float rate = 0.0f;
    ObjectNodeEmitterBlueprint *ep = emitterBlueprint;
    if (ep->flip.flag0 != 0)
    {
        unsigned int frameCount = ep->flip.flag2 * ep->flip.flag1;
        rate = (ep->flip.unk4 * dt) / (float)frameCount;
    }
    unsigned int count = GetParticleCount();
    unsigned int index = 0;
    if (count > 0)
    {
        do
        {
            PhysicsSpriteParticle *p = &particles[index];
            float zero = 0.0f;
            if (p->age >= zero)
            {
                p->age += dt;
            }
            bool updateOrientation = false;
            if (p->touchedWorld == 1)
            {
                SpawnSplat(p);
            removeParticle:
                RemoveParticleSwapLast(index, &particles);
                --index;
                --count;
            }
            else
            {
                if (p->age < zero || 1.0 <= p->inverseLife * p->age)
                    goto removeParticle;
                p->UpdateFromPhysics(updateContext, &params, dt);
                updateOrientation = true;
            }
            if (updateOrientation)
            {
                p->UpdateOrientation(updateContext, &params, dt);
                p->flipbookPosition += static_cast<const volatile float &>(rate);
            }
            ++index;
        } while (index < count);
    }
}

// FUNCTION: 0x00552520
template <> void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::Clear()
{
    unsigned int n = particles.size;
    for (unsigned int i = 0; i < n; ++i)
    {
        particles[i].ReleasePhysicsActor();
    }
    particles.SetSize(0);
    SplatObject *b = splatObject;
    if (b != 0)
    {
        unsigned int m = b->arr.size;
        for (unsigned int i = 0; i < m; ++i)
        {
            SplatObject *bb = splatObject;
            bb->vertexPool->ReleaseSlot(bb->arr[i].poolSlot);
        }
        splatObject->arr.SetSize(0);
    }
}

// FUNCTION: 0x005525B0
template <>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::SpawnParticle(
    void *position, void *direction, void *updateContext, bool directionGiven)
{
    if (GetParticleCount() < 0x100)
    {
        particles.SetSize(GetParticleCount() + 1);
        PhysicsSpriteParticle *p = &particles[GetParticleCount() - 1];
        ObjectNodeEmitterSprite<PhysicsSpriteParticle> *__restrict self = this;
        unsigned seed1 = ParticleRandomSeedSpawn * 0x343fd + 0x269ec3;
        double sc = 6.103701889514923e-05;
        float t = (float)(int)((seed1 >> 16) & 0x7fff) * sc - 1.0;
        float life = t * params.lifeRange + params.life;
        if (life <= 0.0f)
        {
            life = params.life;
        }
        seed1 = seed1 * 0x343fd + 0x269ec3;
        p->inverseLife = 1.0f / life;
        p->age = 0.0f;
        PhysicsSpriteParticle *__restrict spinParticle = p;
        unsigned seed2 = (seed1 >> 16) & 0x7fff;
        seed1 = seed1 * 0x343fd + 0x269ec3;
        ParticleRandomSeedSpawn = seed1;
        float t2 = (float)(int)seed2 * sc - 1.0;
        spinParticle->rotationSpeed = t2 * self->params.initialRotationSpeedRange + self->params.initialRotationSpeed;
        float t3 = (float)(int)((seed1 >> 16) & 0x7fff) * sc - 1.0;
        p->scale = t3 * params.scaleRange + 1.0f;

        if (emitterBlueprint->flip.flag3 != 0)
        {
            unsigned seed4 = seed1 * 0x343fd + 0x269ec3;
            ParticleRandomSeedSpawn = seed4;
            p->flipbookPosition = (float)(int)((seed4 >> 16) & 0x7fff) * 3.0518509447574615e-05;
        }
        else
        {
            p->flipbookPosition = 0.0f;
        }
        Birth(p->position.m128_f32, static_cast<const float *>(position), static_cast<const float *>(direction),
              directionGiven);
        if (emitterBlueprint->flags130 & 1)
        {
            p->CreatePhysicsActor(static_cast<Physics::PhysicsScene *>(owner->GetScene()->GetPhysicsScene(0)), this);
        }
        p->InitOrientation(updateContext, &params, emitterBlueprint->unk19C, emitterBlueprint->unk1A0, &worldRotation);
    }
}

// FUNCTION: 0x00552840
template <>
GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::ObjectNodeEmitterSprite(
    Object *owner, ObjectNodeBlueprint *blueprint)
    : ObjectNodeEmitter(owner, blueprint), particles(0x100)
{
    unk50C = false;
    unk510 = 0;
}

// FUNCTION: 0x005528E0
template <>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::UpdateParticles(
    void *updateContext, float dt)
{
    UpdateSplats(dt);
    float rate = 0.0f;
    ObjectNodeEmitterBlueprint *prm = emitterBlueprint;
    if (prm->flip.flag0)
    {
        rate = (prm->flip.unk4 * dt) / (float)(unsigned)(prm->flip.flag2 * prm->flip.flag1);
    }
    unsigned int count = GetParticleCount();
    unsigned int index = 0;
    if (index < count)
    {
        Array<SpriteParticle> *arr = &particles;
        do
        {
            SpriteParticle *p = &(*arr)[index];
            if (p->age >= 0.0f)
            {
                p->age = p->age + dt;
            }

            bool dead = true;
            if (p->touchedWorld == 1)
            {
                SpawnSplat(p);
                int num = static_cast<const volatile unsigned int &>(arr->size);
                unsigned last = num - 1;
                if (index != last)
                {
                    (*arr)[index] = (*arr)[last];
                }
                reinterpret_cast<Stub *>(&(*arr)[index])->NoOp();
                arr->SetSize(last);
                --index;
                --count;
            }
            else
            {
                if (!(p->age < 0.0f))
                    dead = 1.0 <= p->inverseLife * p->age;
                if (dead)
                {
                    int num = static_cast<const volatile unsigned int &>(arr->size);
                    unsigned last = num - 1;
                    if (index != last)
                    {
                        SpriteParticle *from = &(*arr)[last];
                        SpriteParticle *to = &(*arr)[index];
                        *to = *from;
                        last = static_cast<const volatile unsigned &>(last);
                        _ReadWriteBarrier();
                    }
                    reinterpret_cast<Stub *>(&(*arr)[index])->NoOp();
                    arr->SetSize(last);
                    --index;
                    --count;
                }
                else
                {
                    p->Update(updateContext, &params, dt);
                }
            }
            if (!dead)
            {
                p->UpdateOrientation(updateContext, &params, dt);
                p->flipbookPosition += static_cast<const volatile float &>(rate);
            }
            index = index + 1;
        } while (index < count);
    }
}

// FUNCTION: 0x00552A90
template <> void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::Clear()
{
    particles.SetSize(0);
    if (splatObject != 0)
    {
        unsigned int count = splatObject->arr.size;
        unsigned int i = 0;
        if (count > 0)
        {
            do
            {
                SplatObject *splats = splatObject;
                Splat *splat = &splats->arr[i];
                splats->vertexPool->ReleaseSlot(splat->poolSlot);
                ++i;
            } while (i < count);
        }
        splatObject->arr.SetSize(0);
    }
}

// FUNCTION: 0x00552AF0
template <>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::SpawnParticle(void *position,
                                                                                                    void *direction,
                                                                                                    void *updateContext,
                                                                                                    bool directionGiven)
{
    unsigned n = GetParticleCount();
    if (n < 0x100)
    {
        Array<SpriteParticle> *arr = &particles;
        unsigned n2 = GetParticleCount();
        arr->SetSize(n2 + 1);
        unsigned n3 = GetParticleCount();
        SpriteParticle *p = &(*arr)[--n3];
        ObjectNodeEmitterSprite *__restrict self = this;
        unsigned s1 = ParticleRandomSeedSpawn * 0x343fd + 0x269ec3;
        int v1 = (int)((s1 >> 16) & 0x7fff);
        double dv1 = (double)v1;
        float t = (float)(dv1 * 6.103701889514923e-05 - 1.0);
        float life = t * params.lifeRange + params.life;
        float zero = 0.0f;
        if (life <= zero)
        {
            life = params.life;
        }
        s1 = s1 * 0x343fd + 0x269ec3;
        p->inverseLife = 1.0f / life;
        p->age = 0.0f;
        int v2 = (int)((s1 >> 16) & 0x7fff);
        s1 = s1 * 0x343fd + 0x269ec3;
        ParticleRandomSeedSpawn = s1;

        SpriteParticle *__restrict spinParticle = p;
        float t2 = (float)((double)v2 * 6.103701889514923e-05 - 1.0);
        spinParticle->rotationSpeed = t2 * self->params.initialRotationSpeedRange + self->params.initialRotationSpeed;
        int v3 = (int)((s1 >> 16) & 0x7fff);
        float t3 = (float)((double)v3 * 6.103701889514923e-05 - 1.0);
        p->scale = t3 * self->params.scaleRange + 1.0f;
        if (emitterBlueprint->flip.flag3 != 0)
        {
            unsigned s4 = s1 * 0x343fd + 0x269ec3;
            ParticleRandomSeedSpawn = s4;
            int v4 = (int)((s4 >> 16) & 0x7fff);
            p->flipbookPosition = (float)((double)v4 * 3.0518509447574615e-05);
        }
        else
        {
            p->flipbookPosition = 0.0f;
        }
        Birth(p->position.m128_f32, static_cast<const float *>(position), static_cast<const float *>(direction),
              directionGiven);
        if (emitterBlueprint->flags130 & 1)
        {
            static_cast<PhysicsSpriteParticle *>(p)->CreatePhysicsActor(
                static_cast<Physics::PhysicsScene *>(owner->GetScene()->GetPhysicsScene(0)), this);
        }
        p->InitOrientation(updateContext, &params, emitterBlueprint->unk19C, emitterBlueprint->unk1A0, &worldRotation);
    }
}

namespace Physics
{
float __cdecl GetShapeVolume(NxShape *shape);
}
extern Eclipse::IGraphicsInternal *g_graphics;
extern const double g_particleSubstepDivisor;
extern const float g_particleSubstepSeconds;

// One of the actor's shapes at random, or 0 when it has none.
static __forceinline NxShape **RandomShape(Physics::PhysicsActor *actor)
{
    unsigned int count = actor->shapes.size();
    return count != 0 ? actor->shapes.GetOrDefault(abs(rand()) % count) : 0;
}

// FUNCTION: 0x005534C0
template <>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::Update(
    bool presimulate, float presimulateTime)
{
    bool allowed;
    if (g_graphics->IsGameRenderingEnabled() && (emitterBlueprint->flags131 & 2))
        allowed = false;
    else
        allowed = true;
    float zero = 0.0f;
    if (((owner->GetFlags() & 0x20) || allowed) && opacity > zero)
    {
        if (b4dc)
        {
            Clear();
            b4dc = false;
        }
        UpdateMotionFrames(false);
        unsigned int steps;
        float dt;
        if (presimulate)
        {
            if (presimulateTime < zero)
                presimulateTime = owner->slot43()->Get()->presimulateTime;
            steps = (unsigned int)(presimulateTime / g_particleSubstepDivisor);
            if (steps <= 1)
                steps = 1;
            dt = g_particleSubstepSeconds;
        }
        else
        {
            Object *o = owner;
            dt = (float)(Animation::AnimationManager::Get()->GetFrameDelta((o->flags & 0x2000) == 0) *
                         o->animationSpeed);
            steps = 1;
        }
        Vector3f forward(*Vector3::UnitY());
        Vector3f cameraUp(Vector3f::UnitZ());
        Vector3f cameraRight(*Vector3::UnitX());
        Vector3f position;
        Graphics::ISceneInstance *scene = g_graphics->GetCurrentScene();
        if (scene)
        {
            Graphics::ICamera *camera = static_cast<Graphics::ICamera *>(scene->GetCamera());
            if (camera)
            {
                camera->GetForward(&forward.x);
                camera->GetUp(&cameraUp.x);
                camera->GetRight(&cameraRight.x);
                camera->GetPosition(&position.x);
            }
        }
        for (; steps > 0; --steps)
        {
            EmitterUpdateContext context;
            BuildUpdateContext(&context, &position.x, &forward.x, &cameraUp.x, &cameraRight.x);
            __m128 &acceleration = params.worldAcceleration;
            if (params.flags1 & 0x20)
            {
                Math::Vector4f rotated;
                acceleration =
                    Quaternion::RotateVector(&rotated, &static_cast<const Quaternion &>(owner->GetOrientation()),
                                             (Vector3 *)&params.worldAxisAcceleration)
                        ->v;
            }
            else
            {
                acceleration = params.worldAxisAcceleration.v;
            }
            UpdateParticles(&context, dt);
            if ((owner->GetFlags() & 1) == 0)
            {
                params.spawnAccumulator = zero;
                return;
            }
            Vector3f movement(_mm_sub_ps(worldPosition.v, previousWorldPosition.v));
            unsigned int count = ComputeSpawnCount(&movement.x, dt);
            if (particles.GetCapacity() < 0x100)
                particles.SetCapacity(0x100);
            Vector3f spawnPosition;
            Vector3f spawnDirection;
            if (b4c0)
            {
                if (count > 0)
                {
                    EmitterAttachmentShape *it;
                    EmitterAttachmentShape *end;
                    shapes.GetRange(&it, &end);
                    for (; it != end; ++it)
                    {
                        Physics::PhysicsActor *actor = static_cast<Physics::PhysicsActor *>(it->actor);
                        if (actor == 0)
                            continue;
                        NxShape **shape = RandomShape(actor);
                        if (shape == 0)
                            continue;
                        NxShape *nx = *shape;
                        float volume = Physics::GetShapeVolume(nx);
                        float accumulated = (float)count * (volume / f4d4) + it->unk4;
                        it->unk4 = accumulated;
                        if (accumulated > 1.0f)
                        {
                            unsigned int n = DAO_FloatToInt(it->unk4);
                            it->unk4 = it->unk4 - (float)n;
                            for (unsigned int k = 0; k < n; ++k)
                            {
                                if (it->spawnOnSurface)
                                {
                                    reinterpret_cast<Physics::ShapePointAndNormalSampler>(
                                        &Physics::GetRandomPointAndNormalInShape)(actor, *shape, &spawnPosition,
                                                                                  &spawnDirection);
                                }
                                else
                                {
                                    NxShape *target = *shape;
                                    Math::Vector4f point;
                                    spawnPosition = *reinterpret_cast<const Vector3f *>(
                                        reinterpret_cast<Physics::ShapePointSampler>(&Physics::GetRandomPointInShape)(
                                            actor, &point.x, target));
                                }
                                SpawnParticle(&spawnPosition, &spawnDirection, &context, it->useNormalForVelocity);
                            }
                        }
                    }
                }
            }
            else
            {
                Vector3f emitPosition;
                bool evenlySpaced;
                unsigned char flags = emitterBlueprint->flags130;
                if ((flags & 4) && (flags & 0x20))
                    evenlySpaced = true;
                else
                    evenlySpaced = false;
                for (unsigned int i = 0; i < count; ++i)
                {
                    __m128 base;
                    __m128 offset = _mm_setzero_ps();
                    if (evenlySpaced)
                    {
                        Vector3f step = movement * (float)(i + 1);
                        Math::Vector4f divided;
                        base = ((Math::Vector4f *)Vector3::DivideScalar(&divided, &step, (float)count))->v;
                        offset = previousWorldPosition.v;
                    }
                    else
                    {
                        ParticleRandomSeedSpawn = ParticleRandomSeedSpawn * 0x343fd + 0x269ec3;
                        offset = movement
                                     .ScaledDirection((float)((int)((ParticleRandomSeedSpawn >> 16) & 0x7fff) *
                                                              3.0518509447574615e-05))
                                     .simd;
                        base = previousWorldPosition.v;
                    }
                    emitPosition.simd = _mm_add_ps(base, offset);
                    SpawnParticle(&emitPosition, &spawnDirection, &context, false);
                }
            }
        }
    }
    else
    {
        params.spawnAccumulator = zero;
    }
    if (!presimulate)
        Fill();
}

// FUNCTION: 0x00552CF0
template <>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::Update(bool presimulate,
                                                                                             float presimulateTime)
{
    bool allowed;
    if (g_graphics->IsGameRenderingEnabled() && (emitterBlueprint->flags131 & 2))
        allowed = false;
    else
        allowed = true;
    float zero = 0.0f;
    if (((owner->GetFlags() & 0x20) || allowed) && opacity > zero)
    {
        if (b4dc)
        {
            Clear();
            b4dc = false;
        }
        UpdateMotionFrames(false);
        unsigned int steps;
        float dt;
        if (presimulate)
        {
            if (presimulateTime < zero)
                presimulateTime = owner->slot43()->Get()->presimulateTime;
            steps = (unsigned int)(presimulateTime / g_particleSubstepDivisor);
            if (steps <= 1)
                steps = 1;
            dt = g_particleSubstepSeconds;
        }
        else
        {
            Object *o = owner;
            dt = (float)(Animation::AnimationManager::Get()->GetFrameDelta((o->flags & 0x2000) == 0) *
                         o->animationSpeed);
            steps = 1;
        }
        Vector3f forward(*Vector3::UnitY());
        Vector3f cameraUp(Vector3f::UnitZ());
        Vector3f cameraRight(*Vector3::UnitX());
        Vector3f position;
        Graphics::ISceneInstance *scene = g_graphics->GetCurrentScene();
        if (scene)
        {
            Graphics::ICamera *camera = static_cast<Graphics::ICamera *>(scene->GetCamera());
            if (camera)
            {
                camera->GetForward(&forward.x);
                camera->GetUp(&cameraUp.x);
                camera->GetRight(&cameraRight.x);
                camera->GetPosition(&position.x);
            }
        }
        for (; steps > 0; --steps)
        {
            EmitterUpdateContext context;
            BuildUpdateContext(&context, &position.x, &forward.x, &cameraUp.x, &cameraRight.x);
            __m128 &acceleration = params.worldAcceleration;
            if (params.flags1 & 0x20)
            {
                Math::Vector4f rotated;
                acceleration =
                    Quaternion::RotateVector(&rotated, &static_cast<const Quaternion &>(owner->GetOrientation()),
                                             (Vector3 *)&params.worldAxisAcceleration)
                        ->v;
            }
            else
            {
                acceleration = params.worldAxisAcceleration.v;
            }
            UpdateParticles(&context, dt);
            if ((owner->GetFlags() & 1) == 0)
            {
                params.spawnAccumulator = zero;
                return;
            }
            Vector3f movement(_mm_sub_ps(worldPosition.v, previousWorldPosition.v));
            unsigned int count = ComputeSpawnCount(&movement.x, dt);
            if (particles.GetCapacity() < 0x100)
                particles.SetCapacity(0x100);
            Vector3f spawnPosition;
            Vector3f spawnDirection;
            if (b4c0)
            {
                if (count > 0)
                {
                    EmitterAttachmentShape *it;
                    EmitterAttachmentShape *end;
                    shapes.GetRange(&it, &end);
                    for (; it != end; ++it)
                    {
                        Physics::PhysicsActor *actor = static_cast<Physics::PhysicsActor *>(it->actor);
                        if (actor == 0)
                            continue;
                        NxShape **shape = RandomShape(actor);
                        if (shape == 0)
                            continue;
                        NxShape *nx = *shape;
                        float volume = Physics::GetShapeVolume(nx);
                        float accumulated = (float)count * (volume / f4d4) + it->unk4;
                        it->unk4 = accumulated;
                        if (accumulated > 1.0f)
                        {
                            unsigned int n = DAO_FloatToInt(it->unk4);
                            it->unk4 = it->unk4 - (float)n;
                            for (unsigned int k = 0; k < n; ++k)
                            {
                                if (it->spawnOnSurface)
                                {
                                    reinterpret_cast<Physics::ShapePointAndNormalSampler>(
                                        &Physics::GetRandomPointAndNormalInShape)(actor, *shape, &spawnPosition,
                                                                                  &spawnDirection);
                                }
                                else
                                {
                                    NxShape *target = *shape;
                                    Math::Vector4f point;
                                    spawnPosition = *reinterpret_cast<const Vector3f *>(
                                        reinterpret_cast<Physics::ShapePointSampler>(&Physics::GetRandomPointInShape)(
                                            actor, &point.x, target));
                                }
                                SpawnParticle(&spawnPosition, &spawnDirection, &context, it->useNormalForVelocity);
                            }
                        }
                    }
                }
            }
            else
            {
                Vector3f emitPosition;
                bool evenlySpaced;
                unsigned char flags = emitterBlueprint->flags130;
                if ((flags & 4) && (flags & 0x20))
                    evenlySpaced = true;
                else
                    evenlySpaced = false;
                for (unsigned int i = 0; i < count; ++i)
                {
                    __m128 base;
                    __m128 offset = _mm_setzero_ps();
                    if (evenlySpaced)
                    {
                        Vector3f step = movement * (float)(i + 1);
                        Math::Vector4f divided;
                        base = ((Math::Vector4f *)Vector3::DivideScalar(&divided, &step, (float)count))->v;
                        offset = previousWorldPosition.v;
                    }
                    else
                    {
                        ParticleRandomSeedSpawn = ParticleRandomSeedSpawn * 0x343fd + 0x269ec3;
                        offset = movement
                                     .ScaledDirection((float)((int)((ParticleRandomSeedSpawn >> 16) & 0x7fff) *
                                                              3.0518509447574615e-05))
                                     .simd;
                        base = previousWorldPosition.v;
                    }
                    emitPosition.simd = _mm_add_ps(base, offset);
                    SpawnParticle(&emitPosition, &spawnDirection, &context, false);
                }
            }
        }
    }
    else
    {
        params.spawnAccumulator = zero;
    }
    if (!presimulate)
        Fill();
}

template <class T> bool GraphicsStructures::ObjectNodeEmitterSprite<T>::CreateDrawBatch(void *vertexDeclaration)
{
    ReleaseDrawBatch();
    void *vb;
    void *ib;
    if (unk510 == 0)
    {
        ParticleVertexPool *pool = g_particleStandardVertexPool;
        vb = reinterpret_cast<void *>(pool->unk24);
        ib = reinterpret_cast<void *>(pool->unk28);
    }
    else
    {
        ParticleVertexPool *pool = g_particleTangentVertexPool;
        vb = reinterpret_cast<void *>(pool->unk24);
        ib = reinterpret_cast<void *>(pool->unk28);
    }
    D3DDriver::VertexStreamBinding elem;
    int stride = GetVertexStride();
    elem.stream = static_cast<D3DDriver::D3DVertexStreamDriver *>(vb);
    elem.number = 0;
    elem.offset = 0;
    elem.stride = stride;
    ECBase::ECDynArray<D3DDriver::VertexStreamBinding> batch(0);
    batch.push_back(elem);
    Graphics::GraphicsDriver *device = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    drawBatch = device->CreateIndexedBatch(ib, &batch, 0x600, 0, 0, 0, 0, vertexDeclaration, 0x400, 0, 1);
    return true;
}

template <class T> void GraphicsStructures::ObjectNodeEmitterSprite<T>::RenderPasses(void *a, void *b, void *c)
{
    float zero = 0.0f;
    if (!(opacity <= zero))
    {
        if ((owner->GetFlags() & 0x20) != 0)
        {
            if (GetParticleCount() > 0)
            {
                materialInstance->RenderPasses(GetDrawBatch(), a, reinterpret_cast<void *>(1),
                                               static_cast<Graphics::MaterialPass *>(b), reinterpret_cast<unsigned>(c));
            }
        }
    }
}

#include "Graphics/MaterialSemantic.h"
#include "Graphics/MaterialTechnique.h"
#include "Graphics/MaterialObjectManager.h"

template <> void std::vector<Graphics::MaterialPass *>::_Tidy() throw();

static __forceinline Graphics::MaterialObjectInstance *CreateSpriteMaterial(Graphics::MaterialObjectManager *manager,
                                                                            const ECBase::ECString &name)
{
    return static_cast<Graphics::MaterialObjectInstance *>(
        manager->CreateInstance(const_cast<ECBase::ECString *>(&name)));
}

template <class T> bool GraphicsStructures::ObjectNodeEmitterSprite<T>::InitializeDrawBatch()
{
    VertexElement standard[4];
    VertexElement tangent[7];
    bool usesTangents = false;
    if (materialInstance)
    {
        Graphics::MaterialSemantic *semantic = materialInstance->GetSemantic();
        if (semantic)
        {
            Graphics::MaterialTechnique *technique =
                reinterpret_cast<Graphics::MaterialTechnique *>(semantic->GetTechnique());
            if (technique)
            {
                std::vector<Graphics::MaterialPass *> passes(*technique->GetPasses());
                for (unsigned int i = 0; i < passes.size(); ++i)
                {
                    Graphics::MaterialPass **pass = &passes[i];
                    _ReadWriteBarrier();
                    usesTangents |= (*pass)->HasVertexStream(6);
                }
            }
            else
            {
                if (materialInstance)
                {
                    delete materialInstance;
                    materialInstance = 0;
                }
                Graphics::MaterialObjectManager *manager = Graphics::MaterialObjectManager::Get();
                materialInstance = CreateSpriteMaterial(manager, L"default_alpha.mao");
            }
        }
    }
    VertexElement *declaration;
    unsigned int count;
    if (usesTangents)
    {
        declaration = tangent;
        count = 7;
        unk510 = 1;
    }
    else
    {
        declaration = standard;
        count = 4;
        unk510 = 0;
    }
    memset(declaration, 0, count * sizeof(VertexElement));
    bool result = GetVertexDeclaration(declaration);
    if (result)
        result = CreateDrawBatch(declaration) != 0;
    return result;
}

#include "Physics/MaterialPrototype.h"

template <class T> void GraphicsStructures::ObjectNodeEmitterSprite<T>::RegisterPhysics(void *physicsWorld)
{
    if (emitterBlueprint->flags130 & 1)
    {
        Physics::MaterialPrototype *m = 0;
        if (text.empty())
        {
            ECBase::ECString local;
            ECBase::ECString::Format(&local, L"ObjectNodeEmitterSprite_%d", this);
            text = local;
        }
        m = new Physics::MaterialPrototype();
        m->dynamicFriction = params.unkB4;
        m->staticFriction = 0.5f;
        m->restitution = params.unkB0;
        m->name = text;
        static_cast<Physics::IPhysicsScene *>(physicsWorld)->CreateMaterial(m);
    }
}

const float g_particleSubstepSeconds = 0.0666f;
const double g_particleSubstepDivisor = 0.0666f;

#include <fvec.h>
#include "GraphicsStructures/ParticleVertexStandard.h"
#include "GraphicsStructures/ParticleVertexTangent.h"
#include "Math/PointUA4f.h"
#include "Graphics/Batch.h"
#include "Graphics/IRenderableNode.h"

namespace
{
using namespace GraphicsStructures;

static __forceinline unsigned PackParticleColor(const Math::PointUA4f &color)
{
    unsigned alpha = DAO_FloatToInt(color.w * 255.0);
    unsigned red = DAO_FloatToInt(color.x * 255.0);
    unsigned green = DAO_FloatToInt(color.y * 255.0);
    unsigned blue = DAO_FloatToInt(color.z * 255.0);
    return (((((alpha << 8) | (red & 255)) << 8) | (green & 255)) << 8) | (blue & 255);
}

static __forceinline unsigned PackScaledColor(const Math::PointUA4f &color)
{
    unsigned alpha = DAO_FloatToInt(color.w);
    unsigned red = DAO_FloatToInt(color.x);
    unsigned green = DAO_FloatToInt(color.y);
    unsigned blue = DAO_FloatToInt(color.z);
    return (((((alpha << 8) | (red & 255)) << 8) | (green & 255)) << 8) | (blue & 255);
}

static __forceinline void SetStandardVertex(ParticleVertexStandard *v, const Vector3f &p, const Math::Float4 &uv,
                                            unsigned int color)
{
    float z = p.z;
    float y = p.y;
    v->position.x = p.x;
    v->position.y = y;
    v->position.z = z;
    float w = uv.w;
    float t = uv.z;
    float u = uv.y;
    v->texcoord.x = uv.x;
    v->texcoord.y = u;
    v->texcoord.z = t;
    v->texcoord.w = w;
    v->colour = color;
}

template <class T> static __forceinline float Age(const T &particle)
{
    return particle.age;
}

// A particle's age as a fraction of its life: 0 for one that never dies, 1 for a dead one.
template <class T> static __forceinline float PercentLifeElapsed(const T &particle)
{
    float zero = 0.0f;
    float r;
    double p;
    if (particle.inverseLife == -1.0f)
        r = zero;
    else if (particle.age < zero)
        goto dead;
    else if ((p = Age(particle) * particle.inverseLife) >= 1.0f)
    {
    dead:
        r = 1.0f;
    }
    else
        r = (float)p;
    return r;
}

// What a particle that has hit the world puts in its vertices' fourth texture coordinate (the physics particles only).
static __forceinline float TouchedWorld(const SpriteParticle &)
{
    return 0.0f;
}

static __forceinline float TouchedWorld(const PhysicsSpriteParticle &particle)
{
    return particle.touchedWorld ? 1.0f : 0.0f;
}

// The physics particles' actors follow the size their quads are drawn with.
static __forceinline void SetActorRadius(SpriteParticle &, float)
{
}

static __forceinline void SetActorRadius(PhysicsSpriteParticle &particle, float radius)
{
    particle.SetActorRadius(radius);
}

} // namespace
// One quad per particle, facing along its two axes, in the standard vertex format.
template <class T> void GraphicsStructures::ObjectNodeEmitterSprite<T>::FillQuadsStandardVertex()
{
    unsigned int count = GetParticleCount();
    if (count > 0)
    {
        unsigned int quads = count;
        Math::PointUA4f colour(0.0f, 0.0f, 0.0f, 0.0f);
        unsigned int base = 0;
        float scaleX, scaleY;
        Math::Vector4f lowest;
        Math::Vector4f highest;
        highest.x = boundsMin.x;
        highest.y = boundsMin.y;
        highest.z = boundsMin.z;
        lowest.x = boundsMax.x;
        lowest.y = boundsMax.y;
        lowest.z = boundsMax.z;
        float margin = 0.05f;
        ParticleVertexStandard *vertices =
            static_cast<ParticleVertexStandard *>(g_particleStandardVertexPool->Allocate(&quads, &base));
        if (vertices)
        {
            drawBatch->SetStartIndex(0);
            drawBatch->SetFirstVertex(base);
            drawBatch->SetMinVertexIndex(0);
            drawBatch->SetElementCount(quads * 6);
            drawBatch->SetVertexCount((quads * 2) * 2);
            float viewScale = owner->GetScale();
            ECBase::ECDynArray<AgeMapKey> *ageMap = &emitterBlueprint->unk1D4;
            Math::PointUA4f colourMul = *reinterpret_cast<const Math::PointUA4f *>(params.ageMapColorMultiplier);
            float mulX = params.ageMapScaleXMultiplier;
            float mulY = params.ageMapScaleYMultiplier;
            float alpha = distanceFade * opacity;
            for (unsigned int i = 0; i < quads; ++i, vertices += 4)
            {
                T &particle = particles[i];
                float touched = TouchedWorld(particle);
                float size = particle.scale;
                float percent = PercentLifeElapsed(particle);
                emitterBlueprint->EvaluateAgeMap(colour, &scaleX, &scaleY, ageMap, percent, colourMul, mulX, mulY,
                                                 size);
                colour.w = colour.w * alpha;
                reinterpret_cast<Math::Vector4f &>(colour).Saturate();
                unsigned int packed = PackParticleColor(colour);
                scaleX = scaleX * viewScale;
                scaleY = scaleY * viewScale;
                Vector3f right = reinterpret_cast<const Vector3f &>(particle.axisA) * (scaleX * viewScale);
                Vector3f up = reinterpret_cast<const Vector3f &>(particle.axisB) * (viewScale * scaleY);
                Vector3f position(particle.position);
                Vector3f lower(F32vec4(position.simd) - F32vec4(up.simd));
                Vector3f upper(F32vec4(position.simd) + F32vec4(up.simd));
                float flip = particle.flipbookPosition;
                Math::Float4 uv;
                uv.x = 0.0f;
                uv.y = 0.0f;
                uv.z = flip;
                uv.w = touched;
                Vector3f corner(F32vec4(lower.simd) - F32vec4(right.simd));
                SetStandardVertex(&vertices[0], corner, uv, packed);
                uv.y = 1.0f;
                corner.simd = F32vec4(lower.simd) + F32vec4(right.simd);
                SetStandardVertex(&vertices[1], corner, uv, packed);
                uv.x = 1.0f;
                corner.simd = F32vec4(upper.simd) + F32vec4(right.simd);
                SetStandardVertex(&vertices[2], corner, uv, packed);
                uv.y = 0.0f;
                corner.simd = F32vec4(upper.simd) - F32vec4(right.simd);
                SetStandardVertex(&vertices[3], corner, uv, packed);
                float larger = scaleX > scaleY ? scaleX : scaleY;
                margin = margin > larger ? margin : larger;
                highest.v = _mm_max_ps(highest.v, position.simd);
                lowest.v = _mm_min_ps(lowest.v, position.simd);
                SetActorRadius(particle, larger);
            }
            unk50C = true;
        }
        Math::Vector4f marginVector(margin, margin, margin);
        collision.max.v = F32vec4(marginVector.v) + F32vec4(highest.v);
        Math::AABB *box = &collision;
        box->min.v = F32vec4(lowest.v) - F32vec4(marginVector.v);
        b4ec = true;
    }
}
// The same quads with a tangent frame per vertex.
template <class T> void GraphicsStructures::ObjectNodeEmitterSprite<T>::FillQuadsTangentVertex()
{
    unsigned int count = GetParticleCount();
    if (count > 0)
    {
        unsigned int quads = count;
        Math::PointUA4f colour(0.0f, 0.0f, 0.0f, 0.0f);
        Vector3f tangent(0.0f, 0.0f, 0.0f);
        Vector3f binormal(0.0f, 0.0f, 0.0f);
        Vector3f normal(0.0f, 0.0f, 0.0f);
        unsigned int base = 0;
        float scaleX, scaleY;
        Math::Vector4f lowest;
        Math::Vector4f highest;
        highest.x = boundsMin.x;
        highest.y = boundsMin.y;
        highest.z = boundsMin.z;
        lowest.x = boundsMax.x;
        lowest.y = boundsMax.y;
        lowest.z = boundsMax.z;
        float margin = 0.05f;
        ParticleVertexTangent *vertices =
            static_cast<ParticleVertexTangent *>(g_particleTangentVertexPool->Allocate(&quads, &base));
        if (vertices)
        {
            drawBatch->SetStartIndex(0);
            drawBatch->SetFirstVertex(base);
            drawBatch->SetMinVertexIndex(0);
            drawBatch->SetElementCount(quads * 6);
            drawBatch->SetVertexCount((quads * 2) * 2);
            float alpha = distanceFade * opacity;
            unsigned int i = 0;
            if (quads > 0)
            {
                Math::Float4 uv0, uv1, uv2, uv3;
                uv0.x = 0.0f;
                uv0.y = 0.0f;
                uv0.w = 1.0f;
                uv1.x = 0.0f;
                uv1.y = 1.0f;
                uv1.w = 1.0f;
                uv2.x = 1.0f;
                uv2.y = 1.0f;
                uv2.w = 1.0f;
                uv3.x = 1.0f;
                uv3.y = 0.0f;
                uv3.w = 1.0f;
                do
                {
                    T &particle = particles[i];
                    float size = particle.scale;
                    float percent = PercentLifeElapsed(particle);
                    emitterBlueprint->EvaluateAgeMap(
                        colour, &scaleX, &scaleY, &emitterBlueprint->unk1D4, percent,
                        *reinterpret_cast<const Math::PointUA4f *>(params.ageMapColorMultiplier),
                        params.ageMapScaleXMultiplier, params.ageMapScaleYMultiplier, size);
                    colour.w = colour.w * alpha;
                    reinterpret_cast<Math::Vector4f &>(colour).Saturate();
                    *reinterpret_cast<Math::Float4 *>(&colour) =
                        reinterpret_cast<Math::Vector4f &>(colour).Scaled(255.0f);
                    unsigned int packed = PackScaledColor(colour);
                    Vector3f right = reinterpret_cast<const Vector3f &>(particle.axisA) * scaleX;
                    Vector3f up = reinterpret_cast<const Vector3f &>(particle.axisB) * scaleY;
                    Vector3f position(particle.position);
                    Vector3f lower(F32vec4(position.simd) - F32vec4(up.simd));
                    Vector3f upper(F32vec4(position.simd) + F32vec4(up.simd));
                    float flip = particle.flipbookPosition;
                    particle.GetAxisA(tangent);
                    particle.GetAxisB(binormal);
                    particle.GetNormal(normal);
                    uv0.z = flip;
                    Vector3f corner(F32vec4(lower.simd) - F32vec4(right.simd));
                    vertices[0].SetParticleVertexTangent(
                        reinterpret_cast<Vector3 &>(corner), uv0, packed, reinterpret_cast<Vector3 &>(tangent),
                        reinterpret_cast<Vector3 &>(binormal), reinterpret_cast<Vector3 &>(normal));
                    uv1.z = flip;
                    corner.simd = F32vec4(lower.simd) + F32vec4(right.simd);
                    vertices[1].SetParticleVertexTangent(
                        reinterpret_cast<Vector3 &>(corner), uv1, packed, reinterpret_cast<Vector3 &>(tangent),
                        reinterpret_cast<Vector3 &>(binormal), reinterpret_cast<Vector3 &>(normal));
                    uv2.z = flip;
                    corner.simd = F32vec4(upper.simd) + F32vec4(right.simd);
                    vertices[2].SetParticleVertexTangent(
                        reinterpret_cast<Vector3 &>(corner), uv2, packed, reinterpret_cast<Vector3 &>(tangent),
                        reinterpret_cast<Vector3 &>(binormal), reinterpret_cast<Vector3 &>(normal));
                    corner.simd = F32vec4(upper.simd) - F32vec4(right.simd);
                    uv3.z = flip;
                    vertices[3].SetParticleVertexTangent(
                        reinterpret_cast<Vector3 &>(corner), uv3, packed, reinterpret_cast<Vector3 &>(tangent),
                        reinterpret_cast<Vector3 &>(binormal), reinterpret_cast<Vector3 &>(normal));
                    float larger = scaleX > scaleY ? scaleX : scaleY;
                    margin = margin > larger ? margin : larger;
                    highest.v = _mm_max_ps(highest.v, position.simd);
                    lowest.v = _mm_min_ps(lowest.v, position.simd);
                    SetActorRadius(particle, larger);
                    ++i;
                    vertices += 4;
                } while (i < quads);
            }
            unk50C = true;
        }
        Math::Vector4f marginVector(margin, margin, margin);
        Math::AABB *box = &collision;
        box->max.v = F32vec4(marginVector.v) + F32vec4(highest.v);
        box->min.v = F32vec4(lowest.v) - F32vec4(marginVector.v);
        b4ec = true;
    }
}
// FUNCTION: 0x00550860 GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::FillQuadsStandardVertex
template void GraphicsStructures::ObjectNodeEmitterSprite<
    GraphicsStructures::SpriteParticle>::FillQuadsStandardVertex();

// FUNCTION: 0x00551450 GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::FillQuadsStandardVertex
template void GraphicsStructures::ObjectNodeEmitterSprite<
    GraphicsStructures::PhysicsSpriteParticle>::FillQuadsStandardVertex();

// NONMATCHING: 1249 bytes differ; stack frame 0x30 smaller with other slot numbers, the x87 operand order of the first up-axis product and the placement of two stores; the instruction stream is otherwise the exe one
// FUNCTION: 0x00550D80 GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::FillQuadsTangentVertex
template void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::FillQuadsTangentVertex();

// NONMATCHING: 939 bytes differ; same as the SpriteParticle copy 0x00550D80 (stack frame layout, one x87 operand order, two store placements)
// FUNCTION: 0x00551990 GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::FillQuadsTangentVertex
template void GraphicsStructures::ObjectNodeEmitterSprite<
    GraphicsStructures::PhysicsSpriteParticle>::FillQuadsTangentVertex();

// The members both particle types share: one body each, and one copy in the exe.
// FUNCTION: 0x00550040 GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::UpdateWorldTransform
template void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::UpdateWorldTransform(
    void *a, void *b, void *c);
// folded with 0x00550040
template void GraphicsStructures::ObjectNodeEmitterSprite<
    GraphicsStructures::PhysicsSpriteParticle>::UpdateWorldTransform(void *a, void *b, void *c);

// FUNCTION: 0x00550050 GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::GetMemoryFootprint
template void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::GetMemoryFootprint(
    int *a, int *b);
// folded with 0x00550050
template void GraphicsStructures::ObjectNodeEmitterSprite<
    GraphicsStructures::PhysicsSpriteParticle>::GetMemoryFootprint(int *a, int *b);

// FUNCTION: 0x005500E0 GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::Render
template void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::Render(void *context);
// folded with 0x005500E0
template void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::Render(
    void *context);

// FUNCTION: 0x00550260 GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::Fill
template void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::Fill();
// folded with 0x00550260
template void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::Fill();

// FUNCTION: 0x00552260 GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::BakeWorldPlacement
template void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::BakeWorldPlacement();
// folded with 0x00552260
template void GraphicsStructures::ObjectNodeEmitterSprite<
    GraphicsStructures::PhysicsSpriteParticle>::BakeWorldPlacement();

// FUNCTION: 0x00553E50 GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::CreateDrawBatch
template bool GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::CreateDrawBatch(
    void *vertexDeclaration);
// folded with 0x00553E50
template bool GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::CreateDrawBatch(
    void *vertexDeclaration);

// FUNCTION: 0x005847F0 GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::RenderPasses
template void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::RenderPasses(void *a,
                                                                                                            void *b,
                                                                                                            void *c);
// folded with 0x005847F0
template void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::RenderPasses(
    void *a, void *b, void *c);

// FUNCTION: 0x00553C90 GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::InitializeDrawBatch
template bool GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::InitializeDrawBatch();
// folded with 0x00553C90
template bool GraphicsStructures::ObjectNodeEmitterSprite<
    GraphicsStructures::PhysicsSpriteParticle>::InitializeDrawBatch();

// FUNCTION: 0x00550370 GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::RegisterPhysics
template void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::RegisterPhysics(
    void *physicsWorld);
// folded with 0x00550370
template void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::RegisterPhysics(
    void *physicsWorld);

// FUNCTION: 0x00550160 GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::GetVertexDeclaration
template bool GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::GetVertexDeclaration(
    GraphicsStructures::VertexElement *e);
// folded with 0x00550160
template bool GraphicsStructures::ObjectNodeEmitterSprite<
    GraphicsStructures::PhysicsSpriteParticle>::GetVertexDeclaration(GraphicsStructures::VertexElement *e);
