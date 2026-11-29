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
extern unsigned ParticleRandomSeedSpawn;
}

extern GraphicsStructures::ParticleVertexPool *g_particleStandardVertexPool;
extern GraphicsStructures::ParticleVertexPool *g_particleTangentVertexPool;

template <> ECBase::ECDynArray<D3DDriver::VertexStreamBinding>::ECDynArray(unsigned int);
template <> inline ECBase::ECDynArray<D3DDriver::VertexStreamBinding>::~ECDynArray()
{
}
template <> void std::vector<D3DDriver::VertexStreamBinding>::push_back(const D3DDriver::VertexStreamBinding &);
template <> __declspec(nothrow) void std::vector<D3DDriver::VertexStreamBinding>::_Tidy();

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

template <> std::vector<Graphics::MaterialPass *>::vector(const std::vector<Graphics::MaterialPass *> &);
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
