#include "PCH/GraphicsPCH.h"
#include "Math/MathEpsilon.h"
#include "GraphicsStructures/ObjectNodeEmitterSpriteLinked.h"
#include "Graphics/MaterialObjectInstance.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/SpriteParticle.h"
#include "Physics/IPhysicsScene.h"
#include "Graphics/ISceneInstance.h"
#include "GraphicsStructures/PhysicsSpriteParticle.h"
#include "GraphicsStructures/ParticleVertexStandard.h"
#include "GraphicsStructures/ParticleVertexPool.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "Math/Sphere.h"
#include "Math/Vector3f.h"
#include "Math/PointUA4f.h"
#include "Math/Float4.h"
#include "Graphics/Batch.h"
#include "dao_x87.h"
#include <fvec.h>
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DBatch.h"

namespace GraphicsStructures
{
template <>
ObjectNodeEmitterSpriteLinked<SpriteParticle>::ObjectNodeEmitterSpriteLinked(Object *owner,
                                                                             ObjectNodeBlueprint *blueprint);

template <>
ObjectNodeEmitterSpriteLinked<PhysicsSpriteParticle>::ObjectNodeEmitterSpriteLinked(Object *owner,
                                                                                    ObjectNodeBlueprint *blueprint);

template <> void ObjectNodeEmitterSpriteLinked<PhysicsSpriteParticle>::UpdateParticles(void *context, float dt);

template <> void ObjectNodeEmitterSpriteLinked<PhysicsSpriteParticle>::RemoveOldestParticle(unsigned int index);

template <>
void ObjectNodeEmitterSpriteLinked<PhysicsSpriteParticle>::SpawnParticle(void *position, void *direction,
                                                                         void *updateContext, bool directionGiven);

template <> void ObjectNodeEmitterSpriteLinked<PhysicsSpriteParticle>::Clear();

template <> void ObjectNodeEmitterSpriteLinked<PhysicsSpriteParticle>::UnregisterPhysics(void *physicsWorld);

template <> void ObjectNodeEmitterSpriteLinked<SpriteParticle>::UpdateParticles(void *context, float dt);

template <> void ObjectNodeEmitterSpriteLinked<SpriteParticle>::RemoveOldestParticle(unsigned int index);

template <>
void ObjectNodeEmitterSpriteLinked<SpriteParticle>::SpawnParticle(void *position, void *direction, void *updateContext,
                                                                  bool directionGiven);

template <> void ObjectNodeEmitterSpriteLinked<SpriteParticle>::Clear();

template <> void ObjectNodeEmitterSpriteLinked<SpriteParticle>::UnregisterPhysics(void *physicsWorld);

template <class T> unsigned int ObjectNodeEmitterSpriteLinked<T>::GetParticleCount()
{
    unsigned int tail = unk524;
    unsigned int head = unk520;
    unsigned int count = 0;
    if (tail > head)
    {
        count = tail - head;
    }
    if (tail < head)
    {
        count = tail - head + 0x100;
    }
    return count;
}

template <class T> void ObjectNodeEmitterSpriteLinked<T>::Render(void *context)
{
    float zero = 0.0f;
    if (opacity > zero)
    {
        unsigned int count = GetParticleCount();
        if (count > 0 && unk50C == 1)
        {
            materialInstance->Render(GetDrawBatch(), context, 1);
        }
    }
}

template <class T> void ObjectNodeEmitterSprite<T>::RenderPasses(void *a, void *b, void *c)
{
    float zero = 0.0f;
    if (!(opacity <= zero))
    {
        if ((owner->GetFlags() & 0x20) != 0)
        {
            if (GetParticleCount() > 0)
            {
                materialInstance->RenderPasses(GetDrawBatch(), a, 1, static_cast<Graphics::MaterialPass *>(b),
                                               reinterpret_cast<unsigned>(c));
            }
        }
    }
}

template <class T> void ObjectNodeEmitterSpriteLinked<T>::GetMemoryFootprint(int *a, int *b)
{
    int *otherBytes = b;
    int *ownBytes = a;
    *ownBytes = 0;
    *otherBytes = 0;
    *ownBytes += sizeof(*this);
    int own, other;
    ObjectNodeEmitterSprite<T>::GetMemoryFootprint(&own, &other);
    *ownBytes += own;
    *otherBytes += other;
}

// FUNCTION: 0x005846E0 GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::SpriteParticle>::~ObjectNodeEmitterSpriteLinked
template <class T> ObjectNodeEmitterSpriteLinked<T>::~ObjectNodeEmitterSpriteLinked()
{
    ReleaseDrawBatch();
}

// The members both particle types share: one body each, and one copy in the exe.
// FUNCTION: 0x00584760 GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::SpriteParticle>::GetParticleCount

// FUNCTION: 0x00584790 GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::SpriteParticle>::Render

// FUNCTION: 0x005847F0 GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::RenderPasses

// FUNCTION: 0x00584860 GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::SpriteParticle>::GetMemoryFootprint

// FUNCTION: 0x005848A0 GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::PhysicsSpriteParticle>::~ObjectNodeEmitterSpriteLinked

// FUNCTION: 0x00584920
template <class T> __declspec(noinline) unsigned int ObjectNodeEmitterSpriteLinked<T>::NextRingIndex(unsigned int index)
{
    return (index + 1) & 0xff;
}

// FUNCTION: 0x005849F0
template <> void ObjectNodeEmitterSpriteLinked<SpriteParticle>::UnregisterPhysics(void *physicsWorld)
{
    if (emitterBlueprint->flags130 & 1)
    {
        static_cast<Physics::IPhysicsScene *>(physicsWorld)->ReleaseMaterial(&owner->textureVariant);
        unsigned int index = unk520;
        unsigned int end = unk524;
        while (index != end)
        {
            index = NextRingIndex(index);
        }
    }
}

// FUNCTION: 0x00584A50
template <> void ObjectNodeEmitterSpriteLinked<SpriteParticle>::Clear()
{
    unsigned int index = unk520;
    if (index != unk524)
    {
        unsigned int end = static_cast<volatile unsigned int &>(unk524);
        do
        {
            index = NextRingIndex(index);
        } while (index != end);
    }
    unk520 = 0;
    unk524 = 0;
}

// FUNCTION: 0x00584A90
template <>
void ObjectNodeEmitterSpriteLinked<SpriteParticle>::SpawnParticle(void *position, void *direction, void *updateContext,
                                                                  bool directionGiven)
{
    unsigned int cur = unk524;
    unsigned int ring = NextRingIndex(cur);
    unsigned int cnt = emitterBlueprint->ribbonCycleLength;
    if (cnt > 0)
    {
        unk528 = (unk528 + 1) % cnt;
    }
    if (ring != unk520)
    {
        SpriteParticle *p = &particles[cur];
        unsigned int seed = ParticleRandomSeedRibbon * 0x343fd + 0x269ec3;
        int a = (seed >> 16) & 0x7fff;
        p->inverseLife = 1.0f / params.life;
        p->age = 0.0f;
        seed = seed * 0x343fd + 0x269ec3;
        ParticleRandomSeedRibbon = seed;
        p->rotationSpeed =
            (float)(a * 6.103701889514923e-05 - 1.0) * params.initialRotationSpeedRange + params.initialRotationSpeed;
        p->scale =
            (float)((float)(int)((seed >> 16) & 0x7fff) * 6.103701889514923e-05 - 1.0) * params.scaleRange + 1.0f;
        Birth(p->position.m128_f32, static_cast<const float *>(position), static_cast<const float *>(direction), false);
        float local_10[4];
        local_10[0] = 0.0f;
        local_10[1] = 0.0f;
        local_10[2] = 0.0f;
        local_10[3] = 1.0f;
        worldMatrix.ToQuaternion(local_10, owner->GetScale());
        if (emitterBlueprint->flags130 & 1)
        {
            static_cast<PhysicsSpriteParticle *>(p)->CreatePhysicsActor(
                static_cast<Physics::PhysicsScene *>(owner->GetScene()->GetPhysicsScene(0)), this);
        }
        unk524 = ring;
    }
}

// FUNCTION: 0x00584C00
template <> void ObjectNodeEmitterSpriteLinked<SpriteParticle>::RemoveOldestParticle(unsigned int index)
{
    unk520 = NextRingIndex(unk520);
}

// FUNCTION: 0x00584C20
template <> void ObjectNodeEmitterSpriteLinked<SpriteParticle>::UpdateParticles(void *context, float dt)
{
    unsigned int idx = unk520;
    if (idx != unk524)
    {
        do
        {
            SpriteParticle *p = &particles[idx];
            float zero = 0.0f;
            if (p->age >= zero)
            {
                p->age = dt + p->age;
            }
            bool dead = p->age < zero;
            if (!dead)
            {
                dead = 1.0f <= p->inverseLife * p->age;
            }
            if (dead)
            {
                unsigned int index = unk520;
                RemoveOldestParticle(index);
                while (index != idx)
                {
                    index = NextRingIndex(index);
                    RemoveOldestParticle(index);
                }
            }
            else
            {
                p->Update(context, &params, dt);
            }
            idx = NextRingIndex(idx);
        } while (idx != unk524);
    }
    unsigned int i = unk520;
    if (i != unk524)
    {
        do
        {
            particles[i].UpdateOrientation(context, &params, dt);
            i = NextRingIndex(i);
        } while (i != unk524);
    }
}

// FUNCTION: 0x00584D40
template <> void ObjectNodeEmitterSpriteLinked<PhysicsSpriteParticle>::UnregisterPhysics(void *physicsWorld)
{
    if (emitterBlueprint->flags130 & 1)
    {
        static_cast<Physics::IPhysicsScene *>(physicsWorld)->ReleaseMaterial(&owner->textureVariant);
        unsigned int index = unk520;
        if (index != unk524)
        {
            do
            {
                particles[index].ReleasePhysicsActor();
                index = NextRingIndex(index);
            } while (index != unk524);
        }
    }
}

// FUNCTION: 0x00584DB0
template <> void ObjectNodeEmitterSpriteLinked<PhysicsSpriteParticle>::Clear()
{
    unsigned int index = unk520;
    if (index != unk524)
    {
        do
        {
            particles[index].ReleasePhysicsActor();
            index = NextRingIndex(index);
        } while (index != unk524);
    }
    unk520 = 0;
    unk524 = 0;
}

} // namespace GraphicsStructures
unsigned int GraphicsStructures::ParticleRandomSeedRibbon;

extern GraphicsStructures::ParticleVertexPool *g_particleStandardVertexPool;

namespace GraphicsStructures
{
// FUNCTION: 0x00584E10
template <>
void ObjectNodeEmitterSpriteLinked<PhysicsSpriteParticle>::SpawnParticle(void *position, void *direction,
                                                                         void *updateContext, bool directionGiven)
{
    unsigned int idx = unk524;
    unsigned int next = NextRingIndex(idx);
    unsigned int count = emitterBlueprint->ribbonCycleLength;
    if (count > 0)
    {
        unk528 = (unk528 + 1) % count;
    }
    if (next != unk520)
    {
        PhysicsSpriteParticle *__restrict p = &particles[idx];
        ObjectNodeEmitterSpriteLinked<PhysicsSpriteParticle> *__restrict self = this;
        unsigned int s1 = ParticleRandomSeedRibbon * 0x343fd + 0x269ec3;
        int r1 = (int)((s1 >> 16) & 0x7fff);
        p->inverseLife = 1.0f / params.life;
        p->age = 0.0f;
        p->rotationSpeed = (float)((float)r1 * 6.103701889514923e-05 - 1.0) * self->params.initialRotationSpeedRange +
                           self->params.initialRotationSpeed;
        ParticleRandomSeedRibbon = s1 * 0x343fd + 0x269ec3;
        p->scale = (float)((float)(int)((ParticleRandomSeedRibbon >> 16) & 0x7fff) * 6.103701889514923e-05 - 1.0) *
                       self->params.scaleRange +
                   1.0;
        Birth(p->position.m128_f32, static_cast<const float *>(position), static_cast<const float *>(direction), false);
        Quaternion q(0.0f, 0.0f, 0.0f, 1.0f);
        worldMatrix.ToQuaternion(&q.x, (float)owner->GetScale());
        if ((emitterBlueprint->flags130 & 1) != 0)
        {
            p->CreatePhysicsActor(static_cast<Physics::PhysicsScene *>(owner->GetScene()->GetPhysicsScene(0)), this);
        }
        unk524 = next;
    }
}

static __forceinline unsigned PackLinkedColor(const Math::Float4 &color)
{
    unsigned alpha = DAO_FloatToInt(color.w);
    unsigned red = DAO_FloatToInt(color.x);
    unsigned green = DAO_FloatToInt(color.y);
    unsigned blue = DAO_FloatToInt(color.z);
    return (((((alpha << 8) | (red & 255)) << 8) | (green & 255)) << 8) | (blue & 255);
}

static __forceinline Math::Vector4f &AsColorVec4(Math::Float4 &v)
{
    return reinterpret_cast<Math::Vector4f &>(v);
}

static __forceinline Math::PointUA4f &AsColorPoint(Math::Float4 &v)
{
    return reinterpret_cast<Math::PointUA4f &>(v);
}

static __forceinline void AssignLinkedColor(Math::Float4 &dst, const Math::Float4 &src)
{
    memcpy(&dst, &src, sizeof(dst));
}

static __forceinline const Math::PointUA4f &AsPointUA4f(const float *p)
{
    return *reinterpret_cast<const Math::PointUA4f *>(p);
}

static __forceinline Vector3 &AsVector3(Math::Vector4f &v)
{
    return reinterpret_cast<Vector3 &>(v);
}

static __forceinline __m128 ScaleAxis(const __m128 &axis, float scale)
{
    return (reinterpret_cast<const Vector3f &>(axis).ScaledDirection(scale)).simd;
}

static __forceinline Math::Float4 MakeTexCoord(float u, float v, float w, float a)
{
    Math::Float4 t;
    t.x = u;
    t.y = v;
    t.z = w;
    t.w = a;
    return t;
}

// The ribbon: one quad between each particle and the next, widened along the mean of their second axes.
template <class T> void ObjectNodeEmitterSpriteLinked<T>::Fill()
{
    unk50C = false;
    float zero = 0.0f;
    if (!(opacity <= zero) && (owner->GetFlags() & 0x20))
    {
        unsigned int count = GetParticleCount();
        unsigned int cycle = emitterBlueprint->ribbonCycleLength;
        float alpha = distanceFade * opacity;
        if (count > 0)
        {
            unsigned int segment;
            unsigned int divisor;
            if (cycle == 0)
            {
                segment = cycle;
                divisor = count;
            }
            else
            {
                divisor = cycle;
                segment = (unk528 - count % cycle + cycle + 1) % cycle;
            }
            float flipStep = 0.0f;
            float previousV = 0.0f;
            if (emitterBlueprint->flip.flag0)
            {
                unsigned int columns = emitterBlueprint->flip.flag1;
                float rate = emitterBlueprint->flip.framesPerSecond;
                unsigned int rows = emitterBlueprint->flip.flag2;
                double advance = owner->GetFrameDelta() * rate;
                unsigned int totalFrames = rows * columns;
                flipStep = (float)(advance / (double)totalFrames);
            }
            Math::Sphere sphere;
            unsigned int base = 0;
            unsigned int quads = count;
            ParticleVertexStandard *vertices =
                static_cast<ParticleVertexStandard *>(g_particleStandardVertexPool->Allocate(&quads, &base));
            if (vertices)
            {
                Math::Float4 colour;
                colour.x = 0.0f;
                colour.y = 0.0f;
                colour.z = 0.0f;
                colour.w = 0.0f;
                Vector3f currentPosition(0.0f, 0.0f, 0.0f);
                T *first = &particles[unk520];
                ObjectNodeEmitterBlueprint *blueprint = emitterBlueprint;
                float scaleX, scaleY;
                blueprint->EvaluateAgeMap(AsColorPoint(colour), &scaleX, &scaleY, &blueprint->ageMap,
                                          first->GetPercentLifeElapsed(), AsPointUA4f(params.ageMapColorMultiplier),
                                          params.ageMapScaleXMultiplier, params.ageMapScaleYMultiplier, first->scale);
                Math::Vector4f previousPosition(first->position);
                Math::Vector4f up;
                up.v = ScaleAxis(first->axisB, scaleY);
                colour.w = colour.w * alpha;
                AsColorVec4(colour).Saturate();
                AssignLinkedColor(colour, AsColorVec4(colour).Scaled(255.0f));
                unsigned int packed = PackLinkedColor(colour);
                drawBatch->SetStartIndex(0);
                drawBatch->SetFirstVertex(base);
                drawBatch->SetMinVertexIndex(0);
                drawBatch->SetElementCount(quads * 6);
                drawBatch->SetVertexCount((quads * 2) * 2);
                unk52C = flipStep + unk52C;
                unsigned int current = unk520;
                if (current != unk524)
                {
                    float segments = (float)divisor;
                    do
                    {
                        float startV;
                        if (cycle > 0)
                            startV = (float)segment / segments;
                        else
                            startV = previousV;
                        unsigned int nextSegment = segment + 1;
                        previousV = (float)nextSegment / segments;
                        T *particle = &particles[current];
                        Math::Vector4f flipVec;
                        flipVec.z = unk52C;
                        Math::Vector4f corner;
                        corner.v = F32vec4(previousPosition.v) + F32vec4(up.v);
                        vertices[0].SetParticleVertexStandard(AsVector3(corner),
                                                              MakeTexCoord(1.0f, startV, flipVec.z, 1.0f), packed);
                        corner.v = F32vec4(previousPosition.v) - F32vec4(up.v);
                        vertices[1].SetParticleVertexStandard(AsVector3(corner),
                                                              MakeTexCoord(0.0f, startV, flipVec.z, 1.0f), packed);
                        unsigned int nextIndex = NextRingIndex(current);
                        if (nextIndex != unk524)
                        {
                            T *next = &particles[nextIndex];
                            float width = scaleY;
                            const Math::Vector4f *unit = Vector3::Normalized(
                                &Math::Vector4f(),
                                static_cast<const Math::Vector4f *>(Vector3::DivideScalar(
                                    &Math::Vector4f(), &Math::Vector4f(F32vec4(next->axisB) + F32vec4(particle->axisB)),
                                    2.0f)));
                            up.v = ScaleAxis(unit->v, width);
                            currentPosition.simd = next->position;
                            emitterBlueprint->EvaluateAgeMap(
                                AsColorPoint(colour), &scaleX, &scaleY, &emitterBlueprint->ageMap,
                                next->GetPercentLifeElapsed(), AsPointUA4f(params.ageMapColorMultiplier),
                                params.ageMapScaleXMultiplier, params.ageMapScaleYMultiplier, next->scale);
                            AssignLinkedColor(colour, AsColorVec4(colour).Scaled(255.0f));
                            packed = PackLinkedColor(colour);
                            current = nextIndex;
                        }
                        else
                        {
                            up.v = ScaleAxis(particle->axisB, scaleY);
                            static_cast<ObjectNode *>(this)->GetWorldTranslationXYZ(&currentPosition.x);
                            current = nextIndex;
                        }
                        corner.v = F32vec4(currentPosition.simd) - F32vec4(up.v);
                        vertices[2].SetParticleVertexStandard(AsVector3(corner),
                                                              MakeTexCoord(0.0f, previousV, flipVec.z, 1.0f), packed);
                        corner.v = F32vec4(currentPosition.simd) + F32vec4(up.v);
                        vertices[3].SetParticleVertexStandard(AsVector3(corner),
                                                              MakeTexCoord(1.0f, previousV, flipVec.z, 1.0f), packed);
                        segment = nextSegment % divisor;
                        vertices += 4;
                        previousPosition.v = currentPosition.simd;
                    } while (current != unk524);
                }
                unk50C = true;
            }
        }
    }
}

// FUNCTION: 0x00584F80
template <> void ObjectNodeEmitterSpriteLinked<PhysicsSpriteParticle>::RemoveOldestParticle(unsigned int index)
{
    particles[index].ReleasePhysicsActor();
    unk520 = NextRingIndex(unk520);
}

// FUNCTION: 0x00584FC0
template <> void ObjectNodeEmitterSpriteLinked<PhysicsSpriteParticle>::UpdateParticles(void *context, float dt)
{
    unsigned int idx = unk520;
    if (idx != unk524)
    {
        do
        {
            PhysicsSpriteParticle *p = &particles[idx];
            float zero = 0.0f;
            if (p->age >= zero)
            {
                p->age = dt + p->age;
            }
            bool dead = p->age < zero;
            if (!dead)
            {
                dead = 1.0f <= p->inverseLife * p->age;
            }
            if (dead)
            {
                unsigned int index = unk520;
                RemoveOldestParticle(index);
                while (index != idx)
                {
                    index = NextRingIndex(index);
                    RemoveOldestParticle(index);
                }
            }
            else
            {
                p->UpdateFromPhysics(context, &params, dt);
            }
            idx = NextRingIndex(idx);
        } while (idx != unk524);
    }
    unsigned int i = unk520;
    if (i != unk524)
    {
        do
        {
            particles[i].UpdateOrientation(context, &params, dt);
            i = NextRingIndex(i);
        } while (i != unk524);
    }
}

// NONMATCHING: 141 bytes differ; exact size (1869 B) and frame (sub esp 0x178); slots 0x20/0x24 swapped, commutative addps order, and current index spill before vertices[2] instead of loop latch
// FUNCTION: 0x005850E0 GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::SpriteParticle>::Fill

// FUNCTION: 0x00585830
template <>
ObjectNodeEmitterSpriteLinked<PhysicsSpriteParticle>::ObjectNodeEmitterSpriteLinked(Object *owner,
                                                                                    ObjectNodeBlueprint *blueprint)
    : ObjectNodeEmitterSprite<PhysicsSpriteParticle>(owner, blueprint)
{
    unk52C = 0.0f;
    unk520 = 0;
    unk524 = 0;
    unk528 = 0xffffffff;
    ObjectNodeEmitterBlueprint *obj = static_cast<ObjectNodeEmitterBlueprint *>(blueprint->GetEmitterBlueprint());
    if (obj != 0)
    {
        float v;
        if (obj->flip.flag3 != 0)
        {
            ParticleRandomSeedRibbon = ParticleRandomSeedRibbon * 0x343fd + 0x269ec3;
            v = (float)(int)((ParticleRandomSeedRibbon >> 0x10) & 0x7fff) * 3.0518509447574615e-05;
        }
        else
        {
            v = 0.0f;
        }
        unk52C = v;
    }
    particles.SetSize(0x101);
}

// NONMATCHING: 141 bytes differ; same template body as 0x005850E0 (exact size 1869 B, same 3 minor scheduling/slot differences)
// FUNCTION: 0x00585940 GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::PhysicsSpriteParticle>::Fill

// FUNCTION: 0x00586090
template <>
ObjectNodeEmitterSpriteLinked<SpriteParticle>::ObjectNodeEmitterSpriteLinked(Object *owner,
                                                                             ObjectNodeBlueprint *blueprint)
    : ObjectNodeEmitterSprite<SpriteParticle>(owner, blueprint)
{
    unk52C = 0.0f;
    unk520 = 0;
    unk524 = 0;
    unk528 = 0xffffffff;
    ObjectNodeEmitterBlueprint *obj = static_cast<ObjectNodeEmitterBlueprint *>(blueprint->GetEmitterBlueprint());
    if (obj != 0)
    {
        float v;
        if (obj->flip.flag3 != 0)
        {
            ParticleRandomSeedRibbon = ParticleRandomSeedRibbon * 0x343fd + 0x269ec3;
            v = (float)(int)((ParticleRandomSeedRibbon >> 0x10) & 0x7fff) * 3.0518509447574615e-05;
        }
        else
        {
            v = 0.0f;
        }
        unk52C = v;
    }
    particles.SetSize(0x101);
}

} // namespace GraphicsStructures
// the particle pool's indexed batch: the arguments are evaluated before the
// call's constant pushes (the exe keeps the zero in a register for them)
static __forceinline Graphics::Batch *CreateParticleBatch(Graphics::GraphicsDriver *device, void *indexBuffer,
                                                          void *streams, void *declaration)
{
    return device->CreateIndexedBatch(indexBuffer, streams, 0x600, 0, 0, 0, 0, declaration, 0x400, 0, 1);
}

// FUNCTION: 0x005861A0 GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::SpriteParticle>::CreateDrawBatch
template <class T> bool GraphicsStructures::ObjectNodeEmitterSpriteLinked<T>::CreateDrawBatch(void *declaration)
{
    this->ReleaseDrawBatch();
    int stride = this->GetVertexStride();
    D3DDriver::VertexStreamBinding elem;
    elem.stream = reinterpret_cast<D3DDriver::D3DVertexStreamDriver *>(g_particleStandardVertexPool->vertexBuffer);
    elem.number = 0;
    elem.offset = 0;
    elem.stride = stride;
    ECBase::ECDynArray<D3DDriver::VertexStreamBinding> batch(0);
    batch.push_back(elem);
    Graphics::GraphicsDriver *device = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    this->drawBatch = CreateParticleBatch(device, reinterpret_cast<void *>(g_particleStandardVertexPool->indexBuffer),
                                          &batch, declaration);
    return true;
}
