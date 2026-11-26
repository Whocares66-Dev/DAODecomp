#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/ObjectNodeEmitterSprite.h"
#include "GraphicsStructures/Object.h"
#include <d3d9.h>
#include "GraphicsStructures/VertexElement.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/PhysicsSpriteParticle.h"
#include "GraphicsStructures/SplatObject.h"
#include "GraphicsStructures/SplatObjectVertexPool.h"
#include "Graphics/ISceneInstance.h"

namespace GraphicsStructures {

class ObjectNodeLinked : public ObjectNode {
public:
    void GetMemoryFootprint(int* a, int* b);
};

}

// no header yet for the D3DDriver free functions (0x008699E0)
namespace D3DDriver {
unsigned int GetVertexElementTypeSize(int type);
}

namespace GraphicsStructures { extern unsigned ParticleRandomSeedSpawn; }

// From src/Rendering/0x00550050_GraphicsStructures_ObjectNodeEmitterSprite_GetMemoryFootprint.cpp
// FUNCTION: 0x00550050
void GraphicsStructures::ObjectNodeLinked::GetMemoryFootprint(int* a, int* b)
{
    int* pb = b;
    int* pa = a;
    *pa = 0;
    *pb = 0;
    *pa = *pa + 0x520;
    ObjectNode::GetMemoryFootprint((int*)&a, (int*)&b);
    *pa = *pa + (unsigned int)a;
    *pb = *pb + (unsigned int)b;
}

// From src/Rendering/0x005500C0_GraphicsStructures_ObjectNodeEmitterSprite_GetVertexStride.cpp
// FUNCTION: 0x005500C0
template<>
int GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::GetVertexStride()
{
    int stride = 0;
    switch (unk510) {
    case 0:
        stride = 0x20;
        break;
    case 1:
        stride = 0x44;
        break;
    }
    return stride;
}

// From src/Rendering/0x005500E0_GraphicsStructures_ObjectNodeEmitterSprite_Render.cpp
// FUNCTION: 0x005500E0
template<>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::Render(void* context)
{
    unsigned flags = owner->GetFlags();
    if (flags & 0x20) {
        SubmitSplats(context);
        float zero = 0.0f;
        if (!(opacity <= zero)) {
            unsigned n = GetParticleCount();
            if (n > 0 && unk50C == 1) {
                unk50C = 0;
                materialInstance->Render(GetDrawBatch(), context, reinterpret_cast<void*>(1));
            }
        }
    }
}

// From src/Rendering/0x00550160_GraphicsStructures_ObjectNodeEmitterSprite_GetVertexDeclaration.cpp
// FUNCTION: 0x00550160
template<>
bool GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::GetVertexDeclaration(VertexElement* e)
{
    e[0].stream = 0;
    e[0].unk8 = D3DDECLTYPE_FLOAT3;
    e[0].usage = D3DDECLUSAGE_POSITION;
    e[0].usageIndex = 0;
    e[0].unk14 = 0;
    e[1].stream = 0;
    e[1].unk8 = D3DDECLTYPE_FLOAT4;
    e[1].usage = D3DDECLUSAGE_TEXCOORD;
    e[1].usageIndex = 0;
    e[1].unk14 = 0;
    e[2].stream = 0;
    e[2].unk8 = D3DDECLTYPE_D3DCOLOR;
    e[2].usage = D3DDECLUSAGE_COLOR;
    e[2].usageIndex = 0;
    e[2].unk14 = 0;
    unsigned count;
    if (unk510 == 0) {
        e[3].stream = -1;
        count = 4;
    }
    else {
        e[3].stream = 0;
        e[3].unk8 = D3DDECLTYPE_FLOAT3;
        e[3].usage = D3DDECLUSAGE_NORMAL;
        e[3].usageIndex = 0;
        e[3].unk14 = 0;
        e[4].stream = 0;
        e[4].unk8 = D3DDECLTYPE_FLOAT3;
        e[4].usage = D3DDECLUSAGE_BINORMAL;
        e[4].usageIndex = 0;
        e[4].unk14 = 0;
        e[5].stream = 0;
        e[5].unk8 = D3DDECLTYPE_FLOAT3;
        e[5].usage = D3DDECLUSAGE_TANGENT;
        e[5].usageIndex = 0;
        e[5].unk14 = 0;
        e[6].stream = -1;
        count = 7;
    }
    unsigned i = 0;
    unsigned bound = count - 1;
    if (bound > 0) {
        do {
            int off;
            if (i == 0)
                off = 0;
            else
                off = D3DDriver::GetVertexElementTypeSize(e[i - 1].unk8) + e[i - 1].unk4;
            e[i].unk4 = off;
            ++i;
        } while (i < bound);
    }
    return true;
}

// From src/Rendering/0x00550260_GraphicsStructures_ObjectNodeEmitterSprite_Fill.cpp
// FUNCTION: 0x00550260
template<>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::Fill()
{
    unk50C = false;
    FillSplats();
    float zero = 0.0f;
    if (opacity > zero) {
        if (unk510 == 0) {
            FillQuadsStandardVertex();
            return;
        }
        if (unk510 == 1) {
            FillQuadsTangentVertex();
            return;
        }
    }
}

// From src/Rendering/0x00550780_GraphicsStructures_ObjectNodeEmitterSprite_ObjectNodeEmitterSprite.cpp
// FUNCTION: 0x00550780
template<>
GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::~ObjectNodeEmitterSprite()
{
    ReleaseDrawBatch();
}

// From src/Rendering/0x00551370_GraphicsStructures_ObjectNodeEmitterSprite_ObjectNodeEmitterSprite.cpp
// FUNCTION: 0x00551370
template<>
GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::~ObjectNodeEmitterSprite()
{
    ReleaseDrawBatch();
}

// From src/Rendering/0x005521E0_GraphicsStructures_ObjectNodeEmitterSprite_RemoveParticleSwapLast.cpp
// FUNCTION: 0x005521E0
template<>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::RemoveParticleSwapLast(unsigned int index, Array<PhysicsSpriteParticle>* array)
{
    int count = array->size;
    (*array)[index].ReleasePhysicsActor();
    unsigned int last = count - 1;
    if (index != last) {
        PhysicsSpriteParticle* src = &(*array)[last];
        PhysicsSpriteParticle* dst = &(*array)[index];
        *dst = *src;
        PhysicsSpriteParticle* tail = &(*array)[last];
        tail->physicsScene = 0;
        tail->actor = 0;
    }
    (*array)[index].RebindActorUserData();
    array->SetSize(last);
}

// From src/Rendering/0x00552260_GraphicsStructures_ObjectNodeEmitterSprite_BakeWorldPlacement.cpp
// FUNCTION: 0x00552260
template<>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::BakeWorldPlacement()
{
    float inv;
    Math::Vector4f c;
    Math::Vector4f p;
    float zero = 0.0f;
    p.x = zero;
    p.y = zero;
    p.z = zero;
    p.w = 1.0f;
    GetWorldTranslation((float*)&p);
    if (p.w != 0.0f) {
        inv = 1.0f / p.w;
    } else {
        inv = 1.0f;
    }
    c.x = inv * p.x;
    c.y = (volatile float&)p.y * inv;
    c.z = inv * p.z;
    previousWorldPosition.v = c.v;
    worldPosition.v = c.v;
    int count = children.InlineSize();
    for (int i = 0; i < count; ++i) {
        children[i]->BakeWorldPlacement();
    }
    baked = true;
}

// From src/Rendering/0x00552340_GraphicsStructures_ObjectNodeEmitterSprite_ObjectNodeEmitterSprite.cpp
// FUNCTION: 0x00552340
template<>
GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::ObjectNodeEmitterSprite(Object* owner, ObjectNodeBlueprint* blueprint)
    : ObjectNodeEmitter(owner, blueprint), particles(0x100)
{
    unk50C = false;
    unk510 = 0;
}

// From src/Rendering/0x005523E0_GraphicsStructures_ObjectNodeEmitterSprite_UpdateParticles.cpp
// FUNCTION: 0x005523E0
template<>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::UpdateParticles(void* updateContext, float dt)
{
    UpdateSplats(dt);
    float rate = 0.0f;
    ObjectNodeEmitterBlueprint* ep = emitterBlueprint;
    if (ep->unk200 != 0) {
        unsigned int frameCount = ep->unk202 * ep->unk201;
        rate = (ep->unk204 * dt) / (float)frameCount;
    }
    unsigned int count = GetParticleCount();
    unsigned int index = 0;
    if (count > 0) {
        do {
            PhysicsSpriteParticle* p = &particles[index];
            float zero = 0.0f;
            if (p->age >= zero) {
                p->age += dt;
            }
            bool updateOrientation = false;
            if (p->touchedWorld == 1) {
                SpawnSplat(p);
            removeParticle:
                RemoveParticleSwapLast(index, &particles);
                --index;
                --count;
            } else {
                if (p->age < zero || 1.0 <= p->inverseLife * p->age)
                    goto removeParticle;
                p->UpdateFromPhysics(updateContext, &params, dt);
                updateOrientation = true;
            }
            if (updateOrientation) {
                p->UpdateOrientation(updateContext, &params, dt);
                p->flipbookPosition += static_cast<const volatile float&>(rate);
            }
            ++index;
        } while (index < count);
    }
}

// From src/Rendering/0x00552520_GraphicsStructures_ObjectNodeEmitterSprite_Clear.cpp
// FUNCTION: 0x00552520
template<>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::Clear()
{
    unsigned int n = particles.size;
    for (unsigned int i = 0; i < n; ++i) {
        particles[i].ReleasePhysicsActor();
    }
    particles.SetSize(0);
    SplatObject* b = splatObject;
    if (b != 0) {
        unsigned int m = b->arr.size;
        for (unsigned int i = 0; i < m; ++i) {
            SplatObject* bb = splatObject;
            bb->vertexPool->ReleaseSlot(bb->arr[i].poolSlot);
        }
        splatObject->arr.SetSize(0);
    }
}

// From src/Rendering/0x005525B0_GraphicsStructures_ObjectNodeEmitterSprite_SpawnParticle.cpp
// FUNCTION: 0x005525B0
template<>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::SpawnParticle(void* position, void* direction, void* updateContext, bool directionGiven)
{
    if (GetParticleCount() < 0x100) {
        particles.SetSize(GetParticleCount() + 1);
        PhysicsSpriteParticle* p = &particles[GetParticleCount() - 1];
        ObjectNodeEmitterSprite<PhysicsSpriteParticle>* __restrict self = this;
        unsigned seed1 = ParticleRandomSeedSpawn * 0x343fd + 0x269ec3;
        double sc = 6.103701889514923e-05;
        float t = (float)(int)((seed1 >> 16) & 0x7fff) * sc - 1.0;
        float life = t * params.unk18 + params.unk14;
        if (life <= 0.0f) {
            life = params.unk14;
        }
        seed1 = seed1 * 0x343fd + 0x269ec3;
        p->inverseLife = 1.0f / life;
        p->age = 0.0f;
        PhysicsSpriteParticle* __restrict spinParticle = p;
        unsigned seed2 = (seed1 >> 16) & 0x7fff; seed1 = seed1 * 0x343fd + 0x269ec3;
        ParticleRandomSeedSpawn = seed1;
        float t2 = (float)(int)seed2 * sc - 1.0;
        spinParticle->rotationSpeed = t2 * self->params.unk30 + self->params.unk2C;
        float t3 = (float)(int)((seed1 >> 16) & 0x7fff) * sc - 1.0;
        p->scale = t3 * params.unk38 + 1.0f;

        if (emitterBlueprint->unk203 != 0) {
            unsigned seed4 = seed1 * 0x343fd + 0x269ec3;
            ParticleRandomSeedSpawn = seed4;
            p->flipbookPosition = (float)(int)((seed4 >> 16) & 0x7fff) * 3.0518509447574615e-05;
        } else { p->flipbookPosition = 0.0f; }
        Birth(p->position.m128_f32, static_cast<const float*>(position), static_cast<const float*>(direction), directionGiven);
        if (emitterBlueprint->flags130 & 1) {
            p->CreatePhysicsActor(static_cast<Physics::PhysicsScene*>(owner->GetScene()->GetPhysicsScene(0)), this);
        }
        p->InitOrientation(updateContext, &params, emitterBlueprint->unk19C, emitterBlueprint->unk1A0, &worldRotation);
    }
}

// From src/Rendering/0x00552840_GraphicsStructures_ObjectNodeEmitterSprite_ObjectNodeEmitterSprite.cpp
// FUNCTION: 0x00552840
template<>
GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::ObjectNodeEmitterSprite(Object* owner, ObjectNodeBlueprint* blueprint)
    : ObjectNodeEmitter(owner, blueprint), particles(0x100)
{
    unk50C = false;
    unk510 = 0;
}

// From src/Rendering/0x00552AF0_GraphicsStructures_ObjectNodeEmitterSprite_SpawnParticle.cpp
// FUNCTION: 0x00552AF0
template<>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::SpawnParticle(void* position, void* direction, void* updateContext, bool directionGiven)
{
    unsigned n = GetParticleCount();
    if (n < 0x100) {
        Array<SpriteParticle>* arr = &particles;
        unsigned n2 = GetParticleCount();
        arr->SetSize(n2 + 1);
        unsigned n3 = GetParticleCount();
        SpriteParticle* p = &(*arr)[--n3];
        ObjectNodeEmitterSprite* __restrict self = this;
        unsigned s1 = ParticleRandomSeedSpawn * 0x343fd + 0x269ec3;
        int v1 = (int)((s1 >> 16) & 0x7fff);
        double dv1 = (double)v1;
        float t = (float)(dv1 * 6.103701889514923e-05 - 1.0);
        float life = t * params.unk18 + params.unk14;
        float zero = 0.0f;
        if (life <= zero) {
            life = params.unk14;
        }
        s1 = s1 * 0x343fd + 0x269ec3;
        p->inverseLife = 1.0f / life;
        p->age = 0.0f;
        int v2 = (int)((s1 >> 16) & 0x7fff);
        s1 = s1 * 0x343fd + 0x269ec3;
        ParticleRandomSeedSpawn = s1;

        SpriteParticle* __restrict spinParticle = p;
        float t2 = (float)((double)v2 * 6.103701889514923e-05 - 1.0);
        spinParticle->rotationSpeed = t2 * self->params.unk30 + self->params.unk2C;
        int v3 = (int)((s1 >> 16) & 0x7fff);
        float t3 = (float)((double)v3 * 6.103701889514923e-05 - 1.0);
        p->scale = t3 * self->params.unk38 + 1.0f;
        if (emitterBlueprint->unk203 != 0) {
            unsigned s4 = s1 * 0x343fd + 0x269ec3;
            ParticleRandomSeedSpawn = s4;
            int v4 = (int)((s4 >> 16) & 0x7fff);
            p->flipbookPosition = (float)((double)v4 * 3.0518509447574615e-05);
        } else {
            p->flipbookPosition = 0.0f;
        }
        Birth(p->position.m128_f32, static_cast<const float*>(position), static_cast<const float*>(direction), directionGiven);
        if (emitterBlueprint->flags130 & 1) {
            static_cast<PhysicsSpriteParticle*>(p)->CreatePhysicsActor(
                static_cast<Physics::PhysicsScene*>(owner->GetScene()->GetPhysicsScene(0)), this);
        }
        p->InitOrientation(updateContext, &params, emitterBlueprint->unk19C, emitterBlueprint->unk1A0, &worldRotation);
    }
}

// From src/Rendering/0x005847F0_GraphicsStructures_ObjectNodeEmitterSprite_RenderPasses.cpp
// FUNCTION: 0x005847F0
template<>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::RenderPasses(void* a, void* b, void* c)
{
    float zero = 0.0f;
    if (!(opacity <= zero)) {
        if ((owner->GetFlags() & 0x20) != 0) {
            if (GetParticleCount() > 0) {
                materialInstance->RenderPasses(GetDrawBatch(), a, reinterpret_cast<void*>(1), static_cast<Graphics::MaterialPass*>(b), reinterpret_cast<unsigned>(c));
            }
        }
    }
}
