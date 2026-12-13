#include "PCH/GraphicsPCH.h"
#include "Physics/PhysicsScene.h"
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
#include "Quaternion.h"
#include "Math/PointUA4f.h"
#include "Math/Float4.h"
#include "Graphics/Batch.h"
#include "dao_x87.h"
#include <fvec.h>
#include <d3d9.h>
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DBatch.h"
#include "Graphics/VertexRenderStream.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include "Renderer/VertexStreamList.h"

// FrameBufferEffects.cpp instantiates the stream-list append (0x0087EBD0).
extern template void std::vector<Renderer::VertexStreamEntry>::push_back(const Renderer::VertexStreamEntry &);

namespace GraphicsStructures
{
// ObjectNodeEmitterSprite.cpp
extern template void Array<PhysicsSpriteParticle>::SetSize(unsigned int);
extern template void Array<SpriteParticle>::SetSize(unsigned int);

template <class T> unsigned int ObjectNodeEmitterSpriteLinked<T>::GetParticleCount()
{
    unsigned int tail = ringTail;
    unsigned int head = ringHead;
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

template <class T> void ObjectNodeEmitterSpriteLinked<T>::Render(Renderer::RenderContext *context)
{
    float zero = 0.0f;
    if (opacity > zero)
    {
        unsigned int count = GetParticleCount();
        if (count > 0 && drawBatchFilled == 1)
        {
            materialInstance->Render(GetDrawBatch(), context, 1);
        }
    }
}

template <class T>
void ObjectNodeEmitterSprite<T>::RenderPasses(Renderer::RenderContext *a, Graphics::MaterialPass *b, unsigned int c)
{
    float zero = 0.0f;
    if (!(opacity <= zero))
    {
        if ((owner->GetFlags() & 0x20) != 0)
        {
            if (GetParticleCount() > 0)
            {
                materialInstance->RenderPasses(GetDrawBatch(), a, 1, b, c);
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

// FUNCTION: 0x00584930 GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::SpriteParticle>::`scalar deleting destructor'
// FUNCTION: 0x00584950 GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::PhysicsSpriteParticle>::`scalar deleting destructor'
// FUNCTION: 0x00584970 [thunk]:GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::SpriteParticle>::`vector deleting destructor'
// FUNCTION: 0x00584980 [thunk]:GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::PhysicsSpriteParticle>::`vector deleting destructor'
// FUNCTION: 0x00584990 [thunk]:GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::SpriteParticle>::`vector deleting destructor'
// FUNCTION: 0x005849A0 [thunk]:GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::PhysicsSpriteParticle>::`vector deleting destructor'
// FUNCTION: 0x005849B0 [thunk]:GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::SpriteParticle>::`vector deleting destructor'
// FUNCTION: 0x005849C0 [thunk]:GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::SpriteParticle>::`vector deleting destructor'
// FUNCTION: 0x005849D0 [thunk]:GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::PhysicsSpriteParticle>::`vector deleting destructor'
// FUNCTION: 0x005849E0 [thunk]:GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::PhysicsSpriteParticle>::`vector deleting destructor'

// FUNCTION: 0x005849F0
template <> void ObjectNodeEmitterSpriteLinked<SpriteParticle>::UnregisterPhysics(Physics::IPhysicsScene *physicsWorld)
{
    if (emitterBlueprint->options.physicsEmitter)
    {
        physicsWorld->ReleaseMaterial(&owner->textureVariant);
        unsigned int index = ringHead;
        unsigned int end = ringTail;
        while (index != end)
        {
            index = NextRingIndex(index);
        }
    }
}

// FUNCTION: 0x00584A50
template <> void ObjectNodeEmitterSpriteLinked<SpriteParticle>::Clear()
{
    unsigned int index = ringHead;
    while (index != ringTail)
        index = NextRingIndex(index);
    ringHead = 0;
    ringTail = 0;
}

// FUNCTION: 0x00584A90
template <>
void ObjectNodeEmitterSpriteLinked<SpriteParticle>::SpawnParticle(float *position, float *direction,
                                                                  EmitterUpdateContext *updateContext,
                                                                  bool directionGiven)
{
    unsigned int cur = ringTail;
    unsigned int ring = NextRingIndex(cur);
    unsigned int cnt = emitterBlueprint->ribbonCycleLength;
    if (cnt > 0)
    {
        segmentCursor = (segmentCursor + 1) % cnt;
    }
    if (ring != ringHead)
    {
        SpriteParticle *p = &particles[cur];
        unsigned int seed = ParticleRandomSeedRibbon * 0x343fd + 0x269ec3;
        const double signedScale = 2.0f / 32767.0f;
        const int spinSample = (seed >> 16) & 0x7fff;
        p->inverseLife = 1.0f / params.life;
        p->age = 0.0f;
        seed = seed * 0x343fd + 0x269ec3;
        ParticleRandomSeedRibbon = seed;
        const float spinFactor = static_cast<float>(spinSample * signedScale - 1.0);
        p->rotationSpeed = spinFactor * params.initialRotationSpeedRange + params.initialRotationSpeed;
        const int scaleSample = (seed >> 16) & 0x7fff;
        const float scaleFactor = static_cast<float>(static_cast<float>(scaleSample) * signedScale - 1.0);
        p->scale = scaleFactor * params.scaleRange + 1.0f;
        Birth(&p->position.simd, position, direction, false);
        Quaternion rotation(0.0f, 0.0f, 0.0f, 1.0f);
        worldMatrix.ToQuaternion(&rotation, owner->GetScale());
        if (emitterBlueprint->options.physicsEmitter)
        {
            static_cast<PhysicsSpriteParticle *>(p)->CreatePhysicsActor(
                static_cast<Physics::PhysicsScene *>(owner->GetScene()->GetPhysicsScene(0)), this);
        }
        ringTail = ring;
    }
}

// FUNCTION: 0x00584C00
template <> void ObjectNodeEmitterSpriteLinked<SpriteParticle>::RemoveOldestParticle(unsigned int index)
{
    ringHead = NextRingIndex(ringHead);
}

// FUNCTION: 0x00584C20
template <> void ObjectNodeEmitterSpriteLinked<SpriteParticle>::UpdateParticles(EmitterUpdateContext *context, float dt)
{
    unsigned int idx = ringHead;
    if (idx != ringTail)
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
                unsigned int index = ringHead;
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
        } while (idx != ringTail);
    }
    unsigned int i = ringHead;
    if (i != ringTail)
    {
        do
        {
            particles[i].UpdateOrientation(context, &params, dt);
            i = NextRingIndex(i);
        } while (i != ringTail);
    }
}

// FUNCTION: 0x00584D40
template <>
void ObjectNodeEmitterSpriteLinked<PhysicsSpriteParticle>::UnregisterPhysics(Physics::IPhysicsScene *physicsWorld)
{
    if (emitterBlueprint->options.physicsEmitter)
    {
        physicsWorld->ReleaseMaterial(&owner->textureVariant);
        unsigned int index = ringHead;
        if (index != ringTail)
        {
            do
            {
                particles[index].ReleasePhysicsActor();
                index = NextRingIndex(index);
            } while (index != ringTail);
        }
    }
}

// FUNCTION: 0x00584DB0
template <> void ObjectNodeEmitterSpriteLinked<PhysicsSpriteParticle>::Clear()
{
    unsigned int index = ringHead;
    if (index != ringTail)
    {
        do
        {
            particles[index].ReleasePhysicsActor();
            index = NextRingIndex(index);
        } while (index != ringTail);
    }
    ringHead = 0;
    ringTail = 0;
}

} // namespace GraphicsStructures
unsigned int GraphicsStructures::ParticleRandomSeedRibbon;

extern GraphicsStructures::ParticleVertexPool *g_particleStandardVertexPool;

namespace GraphicsStructures
{
// FUNCTION: 0x00584E10
template <>
void ObjectNodeEmitterSpriteLinked<PhysicsSpriteParticle>::SpawnParticle(float *position, float *direction,
                                                                         EmitterUpdateContext *updateContext,
                                                                         bool directionGiven)
{
    unsigned int idx = ringTail;
    unsigned int next = NextRingIndex(idx);
    unsigned int count = emitterBlueprint->ribbonCycleLength;
    if (count > 0)
    {
        segmentCursor = (segmentCursor + 1) % count;
    }
    if (next != ringHead)
    {
        PhysicsSpriteParticle *__restrict p = &particles[idx];
        ObjectNodeEmitterSpriteLinked<PhysicsSpriteParticle> *__restrict self = this;
        unsigned seed = ParticleRandomSeedRibbon * 0x343fd + 0x269ec3;
        const double signedScale = 2.0f / 32767.0f;
        const int spinSample = (seed >> 16) & 0x7fff;
        p->inverseLife = 1.0f / params.life;
        p->age = 0.0f;
        const float spinFactor = static_cast<float>(spinSample * signedScale - 1.0);
        p->rotationSpeed = spinFactor * self->params.initialRotationSpeedRange + self->params.initialRotationSpeed;
        ParticleRandomSeedRibbon = seed * 0x343fd + 0x269ec3;
        const int scaleSample = (ParticleRandomSeedRibbon >> 16) & 0x7fff;
        const float scaleFactor = static_cast<float>(static_cast<float>(scaleSample) * signedScale - 1.0);
        p->scale = scaleFactor * self->params.scaleRange + 1.0f;
        Birth(&p->position.simd, position, direction, false);
        Quaternion rotation(0.0f, 0.0f, 0.0f, 1.0f);
        worldMatrix.ToQuaternion(&rotation, owner->GetScale());
        if (emitterBlueprint->options.physicsEmitter)
        {
            p->CreatePhysicsActor(static_cast<Physics::PhysicsScene *>(owner->GetScene()->GetPhysicsScene(0)), this);
        }
        ringTail = next;
    }
}

static __forceinline unsigned PackLinkedColor(const Math::PointUA4f &color)
{
    unsigned alpha = DAO_FloatToInt(color.w);
    unsigned red = DAO_FloatToInt(color.x);
    unsigned green = DAO_FloatToInt(color.y);
    unsigned blue = DAO_FloatToInt(color.z);
    return D3DCOLOR_ARGB(alpha, red, green, blue);
}

static __forceinline __m128 ScaleAxis(const __m128 &axis, float scale)
{
    const float *components = axis.m128_f32;
    return Vector3f(components[0] * scale, components[1] * scale, components[2] * scale).simd;
}

// The inline members the ribbon calls out of line (it is their only caller): this unit emits their copies.
// FUNCTION: 0x0053F380 GraphicsStructures::SpriteParticle::GetPercentLifeElapsed

// FUNCTION: 0x00550650 GraphicsStructures::ParticleVertexStandard::SetParticleVertexStandard

// The ribbon: one quad between each particle and the next, widened along the mean of their second axes.
template <class T> void ObjectNodeEmitterSpriteLinked<T>::Fill()
{
    drawBatchFilled = false;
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
                segment = (segmentCursor - count % cycle + cycle + 1) % cycle;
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
                flipStep = static_cast<float>(advance / totalFrames);
            }
            Math::Sphere sphere;
            unsigned int base = 0;
            unsigned int quads = count;
            ParticleVertexStandard *vertices =
                static_cast<ParticleVertexStandard *>(g_particleStandardVertexPool->Allocate(&quads, &base));
            if (vertices)
            {
                Math::PointUA4f colour(0.0f, 0.0f, 0.0f, 0.0f);
                Vector3f currentPosition(0.0f, 0.0f, 0.0f);
                T *first = &particles[ringHead];
                float scaleX, scaleY;
                emitterBlueprint->EvaluateAgeMap(colour, &scaleX, &scaleY, &emitterBlueprint->ageMap,
                                                 first->GetPercentLifeElapsed(), params.ageMapColorMultiplier,
                                                 params.ageMapScaleXMultiplier, params.ageMapScaleYMultiplier,
                                                 first->scale);
                Vector3f previousPosition;
                previousPosition.simd = first->position.simd;
                Vector3f up;
                up.simd = ScaleAxis(first->axisB, scaleY);
                colour.w = colour.w * alpha;
                colour.Saturate();
                colour = colour.Scaled(255.0f);
                unsigned int packed = PackLinkedColor(colour);
                drawBatch->SetStartIndex(0);
                drawBatch->SetFirstVertex(base);
                drawBatch->SetMinVertexIndex(0);
                drawBatch->SetElementCount(quads * 6);
                drawBatch->SetVertexCount((quads * 2) * 2);
                flipPhase = flipStep + flipPhase;
                unsigned int current = ringHead;
                if (current != ringTail)
                {
                    float segments = static_cast<float>(divisor);
                    do
                    {
                        float startV;
                        if (cycle > 0)
                            startV = static_cast<float>(segment) / segments;
                        else
                            startV = previousV;
                        unsigned int nextSegment = segment + 1;
                        previousV = static_cast<float>(nextSegment) / segments;
                        T *particle = &particles[current];
                        Math::Vector4f flipVec;
                        flipVec.z = flipPhase;
                        Vector3f corner;
                        corner.simd = F32vec4(up.simd) + F32vec4(previousPosition.simd);
                        vertices[0].SetParticleVertexStandard(corner, Math::Vector4f(1.0f, startV, flipVec.z, 1.0f),
                                                              packed);
                        corner.simd = F32vec4(previousPosition.simd) - F32vec4(up.simd);
                        vertices[1].SetParticleVertexStandard(corner, Math::Vector4f(0.0f, startV, flipVec.z, 1.0f),
                                                              packed);
                        unsigned int nextIndex = NextRingIndex(current);
                        if (nextIndex != ringTail)
                        {
                            T *next = &particles[nextIndex];
                            float width = scaleY;
                            const Math::Vector4f *unit = Vector3::Normalized(
                                &Math::Vector4f(),
                                Vector3::DivideScalar(&Math::Vector4f(),
                                                      &Math::Vector4f(F32vec4(next->axisB) + F32vec4(particle->axisB)),
                                                      2.0f));
                            up.simd = ScaleAxis(unit->v, width);
                            currentPosition.simd = next->position.simd;
                            emitterBlueprint->EvaluateAgeMap(
                                colour, &scaleX, &scaleY, &emitterBlueprint->ageMap, next->GetPercentLifeElapsed(),
                                params.ageMapColorMultiplier, params.ageMapScaleXMultiplier,
                                params.ageMapScaleYMultiplier, next->scale);
                            colour = colour.Scaled(255.0f);
                            packed = PackLinkedColor(colour);
                        }
                        else
                        {
                            up.simd = ScaleAxis(particle->axisB, scaleY);
                            this->GetWorldTranslationXYZ(&currentPosition.x);
                        }
                        corner.simd = F32vec4(currentPosition.simd) - F32vec4(up.simd);
                        vertices[2].SetParticleVertexStandard(corner, Math::Vector4f(0.0f, previousV, flipVec.z, 1.0f),
                                                              packed);
                        corner.simd = F32vec4(currentPosition.simd) + F32vec4(up.simd);
                        vertices[3].SetParticleVertexStandard(corner, Math::Vector4f(1.0f, previousV, flipVec.z, 1.0f),
                                                              packed);
                        vertices += 4;
                        previousPosition.simd = currentPosition.simd;
                        current = nextIndex;
                        segment = nextSegment % divisor;
                    } while (current != ringTail);
                }
                drawBatchFilled = true;
            }
        }
    }
}

// FUNCTION: 0x00584F80
template <> void ObjectNodeEmitterSpriteLinked<PhysicsSpriteParticle>::RemoveOldestParticle(unsigned int index)
{
    particles[index].ReleasePhysicsActor();
    ringHead = NextRingIndex(ringHead);
}

// FUNCTION: 0x00584FC0
template <>
void ObjectNodeEmitterSpriteLinked<PhysicsSpriteParticle>::UpdateParticles(EmitterUpdateContext *context, float dt)
{
    unsigned int idx = ringHead;
    if (idx != ringTail)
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
                unsigned int index = ringHead;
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
        } while (idx != ringTail);
    }
    unsigned int i = ringHead;
    if (i != ringTail)
    {
        do
        {
            particles[i].UpdateOrientation(context, &params, dt);
            i = NextRingIndex(i);
        } while (i != ringTail);
    }
}

// FUNCTION: 0x005850E0 GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::SpriteParticle>::Fill

// FUNCTION: 0x00585830
template <>
ObjectNodeEmitterSpriteLinked<PhysicsSpriteParticle>::ObjectNodeEmitterSpriteLinked(Object *owner,
                                                                                    ObjectNodeBlueprint *blueprint)
    : ObjectNodeEmitterSprite<PhysicsSpriteParticle>(owner, blueprint)
{
    flipPhase = 0.0f;
    ringHead = 0;
    ringTail = 0;
    segmentCursor = 0xffffffff;
    ObjectNodeEmitterBlueprint *obj = static_cast<ObjectNodeEmitterBlueprint *>(blueprint->GetEmitterBlueprint());
    if (obj != 0)
    {
        float v;
        if (obj->flip.flag3 != 0)
        {
            ParticleRandomSeedRibbon = ParticleRandomSeedRibbon * 0x343fd + 0x269ec3;
            const double unitScale = 1.0f / 32767.0f;
            const int frameSample = (ParticleRandomSeedRibbon >> 16) & 0x7fff;
            v = static_cast<float>(frameSample * unitScale);
        }
        else
        {
            v = 0.0f;
        }
        flipPhase = v;
    }
    particles.SetSize(0x101);
}

// FUNCTION: 0x00585940 GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::PhysicsSpriteParticle>::Fill

// FUNCTION: 0x00586090
template <>
ObjectNodeEmitterSpriteLinked<SpriteParticle>::ObjectNodeEmitterSpriteLinked(Object *owner,
                                                                             ObjectNodeBlueprint *blueprint)
    : ObjectNodeEmitterSprite<SpriteParticle>(owner, blueprint)
{
    flipPhase = 0.0f;
    ringHead = 0;
    ringTail = 0;
    segmentCursor = 0xffffffff;
    ObjectNodeEmitterBlueprint *obj = static_cast<ObjectNodeEmitterBlueprint *>(blueprint->GetEmitterBlueprint());
    if (obj != 0)
    {
        float v;
        if (obj->flip.flag3 != 0)
        {
            ParticleRandomSeedRibbon = ParticleRandomSeedRibbon * 0x343fd + 0x269ec3;
            const double unitScale = 1.0f / 32767.0f;
            const int frameSample = (ParticleRandomSeedRibbon >> 16) & 0x7fff;
            v = static_cast<float>(frameSample * unitScale);
        }
        else
        {
            v = 0.0f;
        }
        flipPhase = v;
    }
    particles.SetSize(0x101);
}

} // namespace GraphicsStructures
// the particle pool's indexed batch: the arguments are evaluated before the
// call's constant pushes (the exe keeps the zero in a register for them)
static __forceinline Graphics::Batch *CreateParticleBatch(Graphics::GraphicsDriver *device,
                                                          Graphics::IndexRenderStream *indexBuffer,
                                                          ECBase::ECDynArray<Renderer::VertexStreamEntry> *streams,
                                                          GraphicsStructures::VertexElement *declaration)
{
    return device->CreateIndexedBatch(indexBuffer, streams, 0x600, 0, 0, 0, 0, declaration, 0x400, 0, 1);
}

// FUNCTION: 0x005861A0 GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::SpriteParticle>::CreateDrawBatch
template <class T>
bool GraphicsStructures::ObjectNodeEmitterSpriteLinked<T>::CreateDrawBatch(VertexElement *declaration)
{
    this->ReleaseDrawBatch();
    int stride = this->GetVertexStride();
    Renderer::VertexStreamEntry elem;
    elem.stream = g_particleStandardVertexPool->vertexBuffer;
    elem.number = 0;
    elem.byteOffset = 0;
    elem.stride = stride;
    ECBase::ECDynArray<Renderer::VertexStreamEntry> batch(0);
    batch.push_back(elem);
    Graphics::GraphicsDriver *device = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    this->drawBatch = CreateParticleBatch(device, g_particleStandardVertexPool->indexBuffer, &batch, declaration);
    return true;
}
