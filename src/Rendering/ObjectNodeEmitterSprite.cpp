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

// FUNCTION: 0x00550040
template <>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::UpdateWorldTransform(void *a,
                                                                                                           void *b,
                                                                                                           void *c)
{
    ObjectNode::UpdateWorldTransform(a, b, c);
}

// FUNCTION: 0x00550050
template <>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::GetMemoryFootprint(int *a, int *b)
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

// FUNCTION: 0x005500E0
template <> void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::Render(void *context)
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

// FUNCTION: 0x00550160
template <>
bool GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::GetVertexDeclaration(
    VertexElement *e)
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

// FUNCTION: 0x00550260
template <> void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::Fill()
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

// FUNCTION: 0x00552260
template <> void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::BakeWorldPlacement()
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

// FUNCTION: 0x00553E50
template <>
bool GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::CreateDrawBatch(
    void *vertexDeclaration)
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

// FUNCTION: 0x005847F0
template <>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::RenderPasses(void *a, void *b,
                                                                                                   void *c)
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

// FUNCTION: 0x00553C90
template <> bool GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::InitializeDrawBatch()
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

// FUNCTION: 0x00550370
template <>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::RegisterPhysics(
    void *physicsWorld)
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

#include "GraphicsStructures/ParticleVertexStandard.h"
#include "GraphicsStructures/ParticleVertexTangent.h"
#include "Math/PointUA4f.h"
#include "Graphics/Batch.h"
#include "Graphics/IRenderableNode.h"

namespace
{
using namespace GraphicsStructures;

static __forceinline float ParticlePercentLifeElapsed(const SpriteParticle &particle)
{
    double fraction;
    if (particle.inverseLife == -1.0f)
        return 0.0f;
    if (particle.age < 0.0f)
        goto expired;

    fraction = static_cast<const volatile float &>(particle.age) * particle.inverseLife;
    if (fraction >= 1.0f)
        goto expired;
    return static_cast<float>(fraction);

expired:
    return 1.0f;
}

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

static __forceinline void SetStandardVertex(ParticleVertexStandard *v, const Math::Vector4f &p, const Math::Float4 &uv,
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
    v->colour = color;
    v->texcoord.y = u;
    v->texcoord.z = t;
    v->texcoord.w = w;
}

template <class T, bool MarkTouched> static __forceinline void FillStandardQuads(ObjectNodeEmitterSprite<T> *self)
{
    unsigned int count = self->GetParticleCount();
    if (count > 0)
    {
        unsigned int quads = count;
        Math::PointUA4f colour(0.0f, 0.0f, 0.0f, 0.0f);
        unsigned int base = 0;
        Math::Vector4f lowest;
        Math::Vector4f highest;
        highest.x = self->boundsMin.x;
        highest.y = self->boundsMin.y;
        highest.z = self->boundsMin.z;
        lowest.x = self->boundsMax.x;
        lowest.y = self->boundsMax.y;
        lowest.z = self->boundsMax.z;
        float margin = 0.05f;
        ParticleVertexStandard *vertices =
            static_cast<ParticleVertexStandard *>(g_particleStandardVertexPool->Allocate(&quads, &base));
        if (vertices)
        {
            self->drawBatch->SetStartIndex(0);
            self->drawBatch->SetFirstVertex(base);
            self->drawBatch->SetMinVertexIndex(0);
            self->drawBatch->SetElementCount(quads * 6);
            self->drawBatch->SetVertexCount((quads * 2) * 2);
            float viewScale = self->owner->GetScale();
            Math::PointUA4f colourMul = *reinterpret_cast<const Math::PointUA4f *>(self->params.ageMapColorMultiplier);
            float mulX = self->params.ageMapScaleXMultiplier;
            float mulY = self->params.ageMapScaleYMultiplier;
            ECBase::ECDynArray<AgeMapKey> *ageMap = &self->emitterBlueprint->unk1D4;
            float alpha = self->distanceFade * self->opacity;
            for (unsigned int i = 0; i < quads; ++i)
            {
                T &particle = self->particles[i];
                float touched = 0.0f;
                if (MarkTouched)
                {
                    if (particle.touchedWorld == 0)
                        touched = 0.0f;
                    else
                        touched = 1.0f;
                }
                float flip = particle.flipbookPosition;
                float scaleX, scaleY;
                float percent;
                double fraction;
                if (particle.inverseLife == -1.0f)
                    percent = 0.0f;
                else if (particle.age < 0.0f)
                    goto expired;
                else if ((fraction = static_cast<const volatile float &>(particle.age) * particle.inverseLife) >= 1.0f)
                {
                expired:
                    percent = 1.0f;
                }
                else
                    percent = static_cast<float>(fraction);
                self->emitterBlueprint->EvaluateAgeMap(colour, &scaleX, &scaleY, ageMap, percent, colourMul, mulX, mulY,
                                                       particle.scale);
                colour.w = colour.w * alpha;
                reinterpret_cast<Math::Vector4f &>(colour).Saturate();
                unsigned int packed = PackParticleColor(colour);
                scaleX = viewScale * scaleX;
                scaleY = scaleY * viewScale;
                float rightScale = scaleX * viewScale;
                Math::Vector4f right;
                right.x = rightScale * particle.axisA.m128_f32[0];
                right.y = particle.axisA.m128_f32[1] * rightScale;
                right.z = particle.axisA.m128_f32[2] * rightScale;
                float upScale = viewScale * scaleY;
                Math::Vector4f up;
                up.x = particle.axisB.m128_f32[0] * upScale;
                up.y = particle.axisB.m128_f32[1] * upScale;
                up.z = particle.axisB.m128_f32[2] * upScale;
                __m128 position = particle.position;
                __m128 lower = _mm_sub_ps(position, up.v);
                __m128 upper = _mm_add_ps(position, up.v);
                Math::Vector4f corner;
                Math::Float4 uv;
                uv.x = 0.0f;
                uv.y = 0.0f;
                uv.z = flip;
                uv.w = touched;
                corner.v = _mm_sub_ps(lower, right.v);
                SetStandardVertex(&vertices[0], corner, uv, packed);
                uv.y = 1.0f;
                corner.v = _mm_add_ps(lower, right.v);
                SetStandardVertex(&vertices[1], corner, uv, packed);
                uv.x = 1.0f;
                corner.v = _mm_add_ps(upper, right.v);
                SetStandardVertex(&vertices[2], corner, uv, packed);
                uv.y = 0.0f;
                corner.v = _mm_sub_ps(upper, right.v);
                SetStandardVertex(&vertices[3], corner, uv, packed);
                float larger = scaleY;
                if (scaleY < scaleX)
                    larger = scaleX;
                if (margin <= larger)
                    margin = larger;
                vertices += 4;
                highest.v = _mm_max_ps(highest.v, position);
                lowest.v = _mm_min_ps(lowest.v, position);
            }
            self->unk50C = true;
        }
        Math::Vector4f marginVector(margin, margin, margin);
        self->collision.max.v = _mm_add_ps(marginVector.v, highest.v);
        self->collision.min.v = _mm_sub_ps(lowest.v, marginVector.v);
        self->b4ec = true;
    }
}
template <class T> static __forceinline void FillTangentQuads(ObjectNodeEmitterSprite<T> *self)
{
    unsigned int count = self->GetParticleCount();
    if (count > 0)
    {
        unsigned int quads = count;
        Math::Vector4f colour(0.0f, 0.0f, 0.0f);
        Vector3f tangent(0.0f, 0.0f, 0.0f);
        Vector3f binormal(0.0f, 0.0f, 0.0f);
        Vector3f normal(0.0f, 0.0f, 0.0f);
        unsigned int base = 0;
        Math::Vector4f highest;
        Math::Vector4f lowest;
        highest.x = self->boundsMin.x;
        highest.y = self->boundsMin.y;
        highest.z = self->boundsMin.z;
        lowest.x = self->boundsMax.x;
        lowest.y = self->boundsMax.y;
        lowest.z = self->boundsMax.z;
        float margin = 0.05f;
        ParticleVertexTangent *vertices =
            static_cast<ParticleVertexTangent *>(g_particleTangentVertexPool->Allocate(&quads, &base));
        if (vertices)
        {
            self->drawBatch->SetStartIndex(0);
            self->drawBatch->SetFirstVertex(base);
            self->drawBatch->SetMinVertexIndex(0);
            self->drawBatch->SetElementCount(quads * 6);
            self->drawBatch->SetVertexCount((quads * 2) * 2);
            float alpha = self->distanceFade * self->opacity;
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
                    T &particle = self->particles[i];
                    float size = particle.scale;
                    float scaleX, scaleY;
                    float percent;
                    double fraction;
                    if (particle.inverseLife == -1.0f)
                        percent = 0.0f;
                    else if (particle.age < 0.0f)
                        goto expired;
                    else if ((fraction = static_cast<const volatile float &>(particle.age) * particle.inverseLife) >=
                             1.0f)
                    {
                    expired:
                        percent = 1.0f;
                    }
                    else
                        percent = static_cast<float>(fraction);
                    self->emitterBlueprint->EvaluateAgeMap(
                        reinterpret_cast<Math::PointUA4f &>(colour), &scaleX, &scaleY, &self->emitterBlueprint->unk1D4,
                        percent, *reinterpret_cast<const Math::PointUA4f *>(self->params.ageMapColorMultiplier),
                        self->params.ageMapScaleXMultiplier, self->params.ageMapScaleYMultiplier, size);
                    colour.w = colour.w * alpha;
                    colour.Saturate();
                    *reinterpret_cast<Math::Float4 *>(&colour) = colour.Scaled(255.0f);
                    unsigned int packed = PackScaledColor(reinterpret_cast<Math::PointUA4f &>(colour));
                    Math::Vector4f right;
                    right.x = scaleX * particle.axisA.m128_f32[0];
                    right.y = particle.axisA.m128_f32[1] * scaleX;
                    right.z = particle.axisA.m128_f32[2] * scaleX;
                    Math::Vector4f up;
                    up.x = scaleY * particle.axisB.m128_f32[0];
                    up.y = particle.axisB.m128_f32[1] * scaleY;
                    up.z = particle.axisB.m128_f32[2] * scaleY;
                    Math::Vector4f position(particle.position);
                    Math::Vector4f lower(_mm_sub_ps(position.v, up.v));
                    Math::Vector4f upper(_mm_add_ps(position.v, up.v));
                    float flip = particle.flipbookPosition;
                    tangent = particle.GetAxisA();
                    binormal = particle.GetAxisB();
                    normal = particle.GetNormal();
                    Math::Vector4f corner;
                    uv0.z = flip;
                    corner.v = _mm_sub_ps(lower.v, right.v);
                    vertices[0].SetParticleVertexTangent(
                        reinterpret_cast<Vector3 &>(corner), uv0, packed, reinterpret_cast<Vector3 &>(tangent),
                        reinterpret_cast<Vector3 &>(binormal), reinterpret_cast<Vector3 &>(normal));
                    uv1.z = flip;
                    corner.v = _mm_add_ps(lower.v, right.v);
                    vertices[1].SetParticleVertexTangent(
                        reinterpret_cast<Vector3 &>(corner), uv1, packed, reinterpret_cast<Vector3 &>(tangent),
                        reinterpret_cast<Vector3 &>(binormal), reinterpret_cast<Vector3 &>(normal));
                    uv2.z = flip;
                    corner.v = _mm_add_ps(upper.v, right.v);
                    vertices[2].SetParticleVertexTangent(
                        reinterpret_cast<Vector3 &>(corner), uv2, packed, reinterpret_cast<Vector3 &>(tangent),
                        reinterpret_cast<Vector3 &>(binormal), reinterpret_cast<Vector3 &>(normal));
                    corner.v = _mm_sub_ps(upper.v, right.v);
                    uv3.z = flip;
                    vertices[3].SetParticleVertexTangent(
                        reinterpret_cast<Vector3 &>(corner), uv3, packed, reinterpret_cast<Vector3 &>(tangent),
                        reinterpret_cast<Vector3 &>(binormal), reinterpret_cast<Vector3 &>(normal));
                    float larger = scaleY;
                    if (scaleY < scaleX)
                        larger = scaleX;
                    if (margin <= larger)
                        margin = larger;
                    highest.v = _mm_max_ps(highest.v, position.v);
                    ++i;
                    vertices += 4;
                    lowest.v = _mm_min_ps(lowest.v, position.v);
                } while (i < quads);
            }
            self->unk50C = true;
        }
        Math::Vector4f marginVector(margin, margin, margin);
        self->collision.max.v = _mm_add_ps(marginVector.v, highest.v);
        self->collision.min.v = _mm_sub_ps(lowest.v, marginVector.v);
        self->b4ec = true;
    }
}

} // namespace

// NONMATCHING: 963 bytes differ; stack slot numbering of the locals and x87 operand order of the first axis multiply; the instruction stream is the exe one
// FUNCTION: 0x00550860
template <>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::FillQuadsStandardVertex()
{
    FillStandardQuads<SpriteParticle, false>(this);
}

// NONMATCHING: 937 bytes differ; stack slot numbering of the locals and x87 operand order of the first axis multiply; the instruction stream is the exe one
// FUNCTION: 0x00551450
template <>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::FillQuadsStandardVertex()
{
    FillStandardQuads<PhysicsSpriteParticle, true>(this);
}

// NONMATCHING: 1350 bytes differ; stack slot numbering, the tangent/binormal/normal getter results copied through a temporary (exe: written in place), x87 operand order of the first axis multiply
// FUNCTION: 0x00550D80
template <>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::FillQuadsTangentVertex()
{
    FillTangentQuads(this);
}

// NONMATCHING: 1355 bytes differ; stack slot numbering, getter results copied through a temporary, x87 operand order of the first axis multiply
// FUNCTION: 0x00551990
template <>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::FillQuadsTangentVertex()
{
    FillTangentQuads(this);
}
