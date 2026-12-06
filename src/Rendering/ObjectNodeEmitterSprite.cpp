#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/SpriteParticle.h"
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
#include <d3d9.h>
#include "GraphicsStructures/VertexElement.h"
#include "GraphicsStructures/ParticleVertexPool.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/GraphicsDriver.h"
#include "Physics/IPhysicsScene.h"
#include "D3DDriver/D3DBatch.h"
#include <intrin.h>
#include "GraphicsStructures/SplatObject.h"
#include "GraphicsStructures/SplatObjectVertexPool.h"
#include "Graphics/MaterialSemantic.h"
#include "Graphics/MaterialTechnique.h"
#include "Graphics/MaterialObjectManager.h"
#include "Physics/MaterialPrototype.h"
#include <fvec.h>
#include "GraphicsStructures/ParticleVertexStandard.h"
#include "GraphicsStructures/ParticleVertexTangent.h"
#include "Math/PointUA4f.h"
#include "Graphics/Batch.h"
#include "Graphics/IRenderableNode.h"

// no header yet for the D3DDriver free functions (0x00869F20)

namespace D3DDriver
{
unsigned int VertexElementSizeOf(int type);

} // namespace D3DDriver

namespace GraphicsStructures
{
unsigned ParticleRandomSeedSpawn;

} // namespace GraphicsStructures
extern GraphicsStructures::ParticleVertexPool *g_particleStandardVertexPool;

extern GraphicsStructures::ParticleVertexPool *g_particleTangentVertexPool;

namespace GraphicsStructures
{
// FUNCTION: 0x0054FEE0
void __cdecl CreateParticleVertexPools(void)
{
    g_particleStandardVertexPool = new ParticleVertexPool(0x20, 0x3fff, 0x100);
    g_particleTangentVertexPool = new ParticleVertexPool(0x44, 0x1388, 0x100);
}

// FUNCTION: 0x0054FFA0
void DestroyParticleVertexPools(void)
{
    if (g_particleStandardVertexPool != 0)
    {
        delete g_particleStandardVertexPool;
    }
    if (g_particleTangentVertexPool != 0)
    {
        delete g_particleTangentVertexPool;
    }
}

// FUNCTION: 0x0054FFD0
void LockParticleVertexPools(void)
{
    g_particleStandardVertexPool->Lock();
    g_particleTangentVertexPool->Lock();
}

// FUNCTION: 0x0054FFF0
void UnlockParticleVertexPools()
{
    g_particleStandardVertexPool->Unlock();
    g_particleTangentVertexPool->Unlock();
}

// FUNCTION: 0x00550010
void ResetParticleVertexPools()
{
    g_particleStandardVertexPool->Reset();
    g_particleTangentVertexPool->Reset();
}
} // namespace GraphicsStructures

// FUNCTION: 0x00550030
template <> int GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::GetKind()
{
    return 6;
}

template <> int GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::GetKind();

template <>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::UnregisterPhysics(
    void *physicsWorld);

template <>
unsigned GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::GetParticleCount();

// folded with 0x00550300 in the exe
template <>
unsigned GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::GetParticleCount()
{
    return particles.size;
}

template <>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::Update(
    bool presimulate, float presimulateTime);

template <>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::Update(bool presimulate,
                                                                                             float presimulateTime);

template <>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::SpawnParticle(
    void *position, void *direction, void *updateContext, bool directionGiven);

template <> void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::Clear();

template <>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::UpdateParticles(
    void *updateContext, float dt);

template <>
GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::ObjectNodeEmitterSprite(
    Object *owner, ObjectNodeBlueprint *blueprint);

template <>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::SpawnParticle(
    void *position, void *direction, void *updateContext, bool directionGiven);

template <> void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::Clear();

template <>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::UpdateParticles(
    void *updateContext, float dt);

template <>
GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::ObjectNodeEmitterSprite(
    Object *owner, ObjectNodeBlueprint *blueprint);

template <>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::RemoveParticleSwapLast(
    unsigned int index, Array<PhysicsSpriteParticle> *array);

template <>
GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::~ObjectNodeEmitterSprite();

template <> GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::~ObjectNodeEmitterSprite();

template <>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::UnregisterPhysics(
    void *physicsWorld);

template <>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::FillQuadsStandardVertex();
template <>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::FillQuadsTangentVertex();
template <>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::FillQuadsStandardVertex();
template <>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::FillQuadsTangentVertex();
template <> void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::BakeWorldPlacement();
template <> void std::vector<Graphics::MaterialPass *>::_Tidy() throw();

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

// FUNCTION: 0x00550090
void GraphicsStructures::ObjectNode::ReleaseDrawBatch()
{
    if (drawBatch != 0)
    {
        Graphics::GraphicsDriver *driver = Graphics::GetSubmitDriver();
        driver->DestroyBatch(drawBatch);
        drawBatch = 0;
    }
}

// FUNCTION: 0x005500C0 GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::GetVertexStride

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
                materialInstance->Render(GetDrawBatch(), context, 1);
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
                off = D3DDriver::VertexElementSizeOf(e[i - 1].type) + e[i - 1].offset;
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
                materialInstance->Render(GetDrawBatch(), context, 1);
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
                off = D3DDriver::VertexElementSizeOf(e[i - 1].type) + e[i - 1].offset;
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

// FUNCTION: 0x005502B0 GraphicsStructures::Array<GraphicsStructures::SpriteParticle>::operator[]
// FUNCTION: 0x005502C0 GraphicsStructures::Array<GraphicsStructures::PhysicsSpriteParticle>::operator[]

// From src/Rendering/0x005502D0_GraphicsStructures_Object_GetFrameDelta.cpp
// FUNCTION: 0x005502D0
double GraphicsStructures::Object::GetFrameDelta()
{
    Animation::AnimationManager *mgr = Animation::AnimationManager::Get();
    return mgr->GetFrameDelta(!((flags >> 13) & 1)) * animationSpeed;
}

// FUNCTION: 0x00550300
template <> unsigned GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::GetParticleCount()
{
    return particles.size;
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
        m->dynamicFriction = params.dynamicFriction;
        m->staticFriction = 0.5f;
        m->restitution = params.restitution;
        m->name = text;
        static_cast<Physics::IPhysicsScene *>(physicsWorld)->CreateMaterial(m);
    }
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

namespace GraphicsStructures
{
// FUNCTION: 0x00550500
template <> Array<SpriteParticle>::~Array()
{
    if (data != 0)
    {
        delete[] data;
    }
}

// FUNCTION: 0x00550530
template <> Array<PhysicsSpriteParticle>::~Array()
{
    delete[] data;
}

// FUNCTION: 0x00550560
template <> void Array<PhysicsSpriteParticle>::SetCapacity(unsigned int n)
{
    PhysicsSpriteParticle *old = data;
    capacity = n;
    data = new PhysicsSpriteParticle[n];
    for (unsigned int i = 0; i < size; ++i)
    {
        data[i].CopyActorFrom(&old[i]);
    }
    if (old != 0)
    {
        delete[] old;
    }
}
} // namespace GraphicsStructures

// FUNCTION: 0x00550650
void GraphicsStructures::ParticleVertexStandard::SetParticleVertexStandard(const Vector3 &p, const Math::Float4 &uv,
                                                                           unsigned int color)
{
    float z = p.z;
    float y = p.y;
    position.x = p.x;
    position.y = y;
    position.z = z;
    float w = uv.w;
    float v = uv.z;
    float t = uv.y;
    texcoord.x = uv.x;
    colour = color;
    texcoord.y = t;
    texcoord.z = v;
    texcoord.w = w;
}

// FUNCTION: 0x005506B0 GraphicsStructures::ParticleVertexTangent::SetParticleVertexTangent

// FUNCTION: 0x00550780
template <> GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::~ObjectNodeEmitterSprite()
{
    ReleaseDrawBatch();
}

namespace Physics
{
float __cdecl GetShapeVolume(NxShape *shape);

} // namespace Physics
extern Eclipse::IGraphicsInternal *g_graphics;

extern const double g_particleSubstepDivisor;

extern const float g_particleSubstepSeconds;

// One of the actor's shapes at random, or 0 when it has none.
static __forceinline Physics::ShapeRef *RandomShape(Physics::PhysicsActor *actor)
{
    unsigned int count = actor->shapes.size();
    return count != 0 ? actor->shapes.GetOrDefault(abs(rand()) % count) : 0;
}

#define RotateWorldAccel(rot, q, axis)                                                                                 \
    (*reinterpret_cast<const __m128 *>(                                                                                \
        Quaternion::RotateVector(reinterpret_cast<Vector3 *>(&(rot)), &(q), (Vector3 *)&(axis))))

static __forceinline const Vector3f &AsVector3fRef(const float *p)
{
    return *reinterpret_cast<const Vector3f *>(p);
}

static __forceinline const Vector3f &AsVector3fRef(const __m128 &v)
{
    return *reinterpret_cast<const Vector3f *>(&v);
}

static __forceinline void *AsBufferPtr(unsigned int handle)
{
    return reinterpret_cast<void *>(handle);
}

static __forceinline Math::Vector4f &AsColorVec4(Math::PointUA4f &c)
{
    return reinterpret_cast<Math::Vector4f &>(c);
}

static __forceinline const Math::PointUA4f &AsAgeColorMul(const float *m)
{
    return *reinterpret_cast<const Math::PointUA4f *>(m);
}

const float g_particleSubstepSeconds = 0.0666f;

const double g_particleSubstepDivisor = 0.0666f;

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

static __forceinline float Age(const SpriteParticle &particle)
{
    return particle.age;
}

// A particle's age as a fraction of its life: 0 for one that never dies, 1 for a dead one.
static __forceinline float PercentLifeElapsed(const SpriteParticle &particle)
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

static __forceinline void SetTangentVertex(ParticleVertexTangent &vertex, const Vector3 &pos, const Math::Vector4f &uv,
                                           unsigned int packed, const Vector3f &tangent, const Vector3f &binormal,
                                           const Vector3f &normal)
{
    vertex.SetParticleVertexTangent(
        pos, reinterpret_cast<const Math::Float4 &>(uv), packed, reinterpret_cast<const Vector3 &>(tangent),
        reinterpret_cast<const Vector3 &>(binormal), reinterpret_cast<const Vector3 &>(normal));
}

static __forceinline void AssignColor(Math::PointUA4f &dst, const Math::Float4 &src)
{
    dst = reinterpret_cast<const Math::PointUA4f &>(src);
}

} // namespace

// FUNCTION: 0x00550860
// One quad per particle, facing along its two axes, in the standard vertex format.
template <>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::FillQuadsStandardVertex()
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
            ECBase::ECDynArray<AgeMapKey> *ageMap = &emitterBlueprint->ageMap;
            Math::PointUA4f colourMul = AsAgeColorMul(params.ageMapColorMultiplier);
            float mulX = params.ageMapScaleXMultiplier;
            float mulY = params.ageMapScaleYMultiplier;
            float alpha = distanceFade * opacity;
            for (unsigned int i = 0; i < quads; ++i, vertices += 4)
            {
                SpriteParticle &particle = particles[i];
                float touched = TouchedWorld(particle);
                float size = particle.scale;
                float percent = PercentLifeElapsed(particle);
                emitterBlueprint->EvaluateAgeMap(colour, &scaleX, &scaleY, ageMap, percent, colourMul, mulX, mulY,
                                                 size);
                colour.w = colour.w * alpha;
                AsColorVec4(colour).Saturate();
                unsigned int packed = PackParticleColor(colour);
                scaleX = scaleX * viewScale;
                scaleY = scaleY * viewScale;
                Vector3f right = AsVector3fRef(particle.axisA) * (scaleX * viewScale);
                Vector3f up = AsVector3fRef(particle.axisB) * (viewScale * scaleY);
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

// FUNCTION: 0x00550D80
template <>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::FillQuadsTangentVertex()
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
                do
                {
                    SpriteParticle &particle = particles[i];
                    float size = particle.scale;
                    float percent = PercentLifeElapsed(particle);
                    emitterBlueprint->EvaluateAgeMap(colour, &scaleX, &scaleY, &emitterBlueprint->ageMap, percent,
                                                     AsAgeColorMul(params.ageMapColorMultiplier),
                                                     params.ageMapScaleXMultiplier, params.ageMapScaleYMultiplier,
                                                     size);
                    colour.w = colour.w * alpha;
                    AsColorVec4(colour).Saturate();
                    AssignColor(colour, AsColorVec4(colour).Scaled(255.0f));
                    unsigned int packed = PackScaledColor(colour);
                    Vector3f right = AsVector3fRef(particle.axisA) * scaleX;
                    const Vector3f &axisB = AsVector3fRef(particle.axisB);
                    float sy = scaleY;
                    Vector3f up(sy * axisB.x, sy * axisB.y, sy * axisB.z);
                    Vector3f position(particle.position);
                    Vector3f lower(F32vec4(position.simd) - F32vec4(up.simd));
                    Vector3f upper(F32vec4(position.simd) + F32vec4(up.simd));
                    Math::Vector4f flipVec;
                    flipVec.z = particle.flipbookPosition;
                    particle.GetAxisA(tangent);
                    particle.GetAxisB(binormal);
                    particle.GetNormal(normal);
                    struct __declspec(align(16)) CornerVec : Vector3
                    {
                        float w;
                        __forceinline CornerVec(__m128 m)
                        {
                            _mm_store_ps(&x, m);
                        }
                        __forceinline void Set(__m128 m)
                        {
                            _mm_store_ps(&x, m);
                        }
                    };
                    CornerVec corner(F32vec4(lower.simd) - F32vec4(right.simd));
                    SetTangentVertex(vertices[0], corner, Math::Vector4f(0.0f, 0.0f, flipVec.z, 1.0f), packed, tangent,
                                     binormal, normal);
                    corner.Set(F32vec4(lower.simd) + F32vec4(right.simd));
                    SetTangentVertex(vertices[1], corner, Math::Vector4f(0.0f, 1.0f, flipVec.z, 1.0f), packed, tangent,
                                     binormal, normal);
                    corner.Set(F32vec4(upper.simd) + F32vec4(right.simd));
                    SetTangentVertex(vertices[2], corner, Math::Vector4f(1.0f, 1.0f, flipVec.z, 1.0f), packed, tangent,
                                     binormal, normal);
                    corner.Set(F32vec4(upper.simd) - F32vec4(right.simd));
                    SetTangentVertex(vertices[3], corner, Math::Vector4f(1.0f, 0.0f, flipVec.z, 1.0f), packed, tangent,
                                     binormal, normal);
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
        collision.max.v = F32vec4(marginVector.v) + F32vec4(highest.v);
        Math::AABB *box = &collision;
        box->min.v = F32vec4(lowest.v) - F32vec4(marginVector.v);
        b4ec = true;
    }
}

// FUNCTION: 0x00551370
template <>
GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::~ObjectNodeEmitterSprite()
{
    ReleaseDrawBatch();
}

// FUNCTION: 0x00551450
// One quad per particle, facing along its two axes, in the standard vertex format.
template <>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::FillQuadsStandardVertex()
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
            ECBase::ECDynArray<AgeMapKey> *ageMap = &emitterBlueprint->ageMap;
            Math::PointUA4f colourMul = AsAgeColorMul(params.ageMapColorMultiplier);
            float mulX = params.ageMapScaleXMultiplier;
            float mulY = params.ageMapScaleYMultiplier;
            float alpha = distanceFade * opacity;
            for (unsigned int i = 0; i < quads; ++i, vertices += 4)
            {
                PhysicsSpriteParticle &particle = particles[i];
                float touched = TouchedWorld(particle);
                float size = particle.scale;
                float percent = PercentLifeElapsed(particle);
                emitterBlueprint->EvaluateAgeMap(colour, &scaleX, &scaleY, ageMap, percent, colourMul, mulX, mulY,
                                                 size);
                colour.w = colour.w * alpha;
                AsColorVec4(colour).Saturate();
                unsigned int packed = PackParticleColor(colour);
                scaleX = scaleX * viewScale;
                scaleY = scaleY * viewScale;
                Vector3f right = AsVector3fRef(particle.axisA) * (scaleX * viewScale);
                Vector3f up = AsVector3fRef(particle.axisB) * (viewScale * scaleY);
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

// FUNCTION: 0x00551990
template <>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::FillQuadsTangentVertex()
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
                do
                {
                    PhysicsSpriteParticle &particle = particles[i];
                    float size = particle.scale;
                    float percent = PercentLifeElapsed(particle);
                    emitterBlueprint->EvaluateAgeMap(colour, &scaleX, &scaleY, &emitterBlueprint->ageMap, percent,
                                                     AsAgeColorMul(params.ageMapColorMultiplier),
                                                     params.ageMapScaleXMultiplier, params.ageMapScaleYMultiplier,
                                                     size);
                    colour.w = colour.w * alpha;
                    AsColorVec4(colour).Saturate();
                    AssignColor(colour, AsColorVec4(colour).Scaled(255.0f));
                    unsigned int packed = PackScaledColor(colour);
                    Vector3f right = AsVector3fRef(particle.axisA) * scaleX;
                    const Vector3f &axisB = AsVector3fRef(particle.axisB);
                    float sy = scaleY;
                    Vector3f up(sy * axisB.x, sy * axisB.y, sy * axisB.z);
                    Vector3f position(particle.position);
                    Vector3f lower(F32vec4(position.simd) - F32vec4(up.simd));
                    Vector3f upper(F32vec4(position.simd) + F32vec4(up.simd));
                    Math::Vector4f flipVec;
                    flipVec.z = particle.flipbookPosition;
                    particle.GetAxisA(tangent);
                    particle.GetAxisB(binormal);
                    particle.GetNormal(normal);
                    struct __declspec(align(16)) CornerVec : Vector3
                    {
                        float w;
                        __forceinline CornerVec(__m128 m)
                        {
                            _mm_store_ps(&x, m);
                        }
                        __forceinline void Set(__m128 m)
                        {
                            _mm_store_ps(&x, m);
                        }
                    };
                    CornerVec corner(F32vec4(lower.simd) - F32vec4(right.simd));
                    SetTangentVertex(vertices[0], corner, Math::Vector4f(0.0f, 0.0f, flipVec.z, 1.0f), packed, tangent,
                                     binormal, normal);
                    corner.Set(F32vec4(lower.simd) + F32vec4(right.simd));
                    SetTangentVertex(vertices[1], corner, Math::Vector4f(0.0f, 1.0f, flipVec.z, 1.0f), packed, tangent,
                                     binormal, normal);
                    corner.Set(F32vec4(upper.simd) + F32vec4(right.simd));
                    SetTangentVertex(vertices[2], corner, Math::Vector4f(1.0f, 1.0f, flipVec.z, 1.0f), packed, tangent,
                                     binormal, normal);
                    corner.Set(F32vec4(upper.simd) - F32vec4(right.simd));
                    SetTangentVertex(vertices[3], corner, Math::Vector4f(1.0f, 0.0f, flipVec.z, 1.0f), packed, tangent,
                                     binormal, normal);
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
        collision.max.v = F32vec4(marginVector.v) + F32vec4(highest.v);
        Math::AABB *box = &collision;
        box->min.v = F32vec4(lowest.v) - F32vec4(marginVector.v);
        b4ec = true;
    }
}

namespace GraphicsStructures
{
// FUNCTION: 0x00551FC0
template <> void Array<SpriteParticle>::SetCapacity(unsigned int n)
{
    unsigned int i;
    SpriteParticle *old = data;
    capacity = n;
    data = new SpriteParticle[n];
    for (i = 0; i < size; ++i)
    {
        const SpriteParticle *source = &old[i];
        SpriteParticle *dest = &data[i];
        dest->position = source->position;
        dest->velocity = source->velocity;
        dest->age = source->age;
        dest->inverseLife = source->inverseLife;
        dest->scale = source->scale;
        dest->rotationSpeed = source->rotationSpeed;
        dest->flipbookPosition = source->flipbookPosition;
        for (unsigned int axis = 0; axis < 3; ++axis)
        {
            dest->axes[axis] = source->axes[axis];
        }
        dest->roll = source->roll;
        dest->movementSpreadDisabled = source->movementSpreadDisabled;
        dest->touchedWorld = source->touchedWorld;
    }
    if (old != 0)
    {
        delete[] old;
    }
}

// FUNCTION: 0x00552150
template <> Array<PhysicsSpriteParticle>::Array(unsigned int n)
{
    size = 0;
    capacity = 0;
    data = 0;
    if (n != 0)
    {
        SetCapacity(n);
    }
}

// FUNCTION: 0x00552180
template <> void Array<PhysicsSpriteParticle>::SetSize(unsigned int n)
{
    if (n == 0)
    {
        if (data != 0)
        {
            delete[] data;
            data = 0;
            capacity = 0;
        }
    }
    else if (n > capacity)
    {
        SetCapacity(n);
    }
    size = n;
}
} // namespace GraphicsStructures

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

template <class T> bool GraphicsStructures::ObjectNodeEmitterSprite<T>::CreateDrawBatch(void *vertexDeclaration)
{
    ReleaseDrawBatch();
    void *vb;
    void *ib;
    if (unk510 == 0)
    {
        ParticleVertexPool *pool = g_particleStandardVertexPool;
        vb = AsBufferPtr(pool->vertexBuffer);
        ib = AsBufferPtr(pool->indexBuffer);
    }
    else
    {
        ParticleVertexPool *pool = g_particleTangentVertexPool;
        vb = AsBufferPtr(pool->vertexBuffer);
        ib = AsBufferPtr(pool->indexBuffer);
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
            Graphics::MaterialTechnique *technique = semantic->GetTechnique();
            if (technique)
            {
                ECBase::ECDynArray<Graphics::MaterialPass *> passes(*technique->GetPasses());
                for (unsigned int i = 0; i < passes.size(); ++i)
                {
                    Graphics::MaterialPass **pass = &passes.ElementAt(i);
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
        m->dynamicFriction = params.dynamicFriction;
        m->staticFriction = 0.5f;
        m->restitution = params.restitution;
        m->name = text;
        static_cast<Physics::IPhysicsScene *>(physicsWorld)->CreateMaterial(m);
    }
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
        rate = (ep->flip.framesPerSecond * dt) / (float)frameCount;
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
        p->InitOrientation(updateContext, &params, emitterBlueprint->initialRollBase,
                           emitterBlueprint->initialRollRange, &worldRotation);
    }
}

namespace GraphicsStructures
{
// FUNCTION: 0x005527B0
template <> Array<SpriteParticle>::Array(unsigned int n)
{
    size = 0;
    capacity = 0;
    data = 0;
    if (n != 0)
    {
        SetCapacity(n);
    }
}

// FUNCTION: 0x005527E0
template <> void Array<SpriteParticle>::SetSize(unsigned int n)
{
    if (n == 0)
    {
        if (data != 0)
        {
            delete[] data;
            data = 0;
            capacity = 0;
        }
    }
    else if (n > capacity)
    {
        SetCapacity(n);
    }
    size = n;
}
} // namespace GraphicsStructures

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
        rate = (prm->flip.framesPerSecond * dt) / (float)(unsigned)(prm->flip.flag2 * prm->flip.flag1);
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
                (*arr)[index].~SpriteParticle();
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
                    (*arr)[index].~SpriteParticle();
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
        p->InitOrientation(updateContext, &params, emitterBlueprint->initialRollBase,
                           emitterBlueprint->initialRollRange, &worldRotation);
    }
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
        Vector3f cameraRight(Vector3f::UnitX());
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
                acceleration = RotateWorldAccel(rotated, static_cast<const Quaternion &>(owner->GetOrientation()),
                                                params.worldAxisAcceleration);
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
                        Physics::ShapeRef *shape = RandomShape(actor);
                        if (shape == 0)
                            continue;
                        NxShape *nx = shape->ptr;
                        float volume = Physics::GetShapeVolume(nx);
                        float accumulated = (float)count * (volume / f4d4) + it->spawnAccumulator;
                        it->spawnAccumulator = accumulated;
                        if (accumulated > 1.0f)
                        {
                            unsigned int n = DAO_FloatToInt(it->spawnAccumulator);
                            it->spawnAccumulator = it->spawnAccumulator - (float)n;
                            for (unsigned int k = 0; k < n; ++k)
                            {
                                if (it->spawnOnSurface)
                                {
                                    actor->GetRandomPointAndNormalInShape(shape->ptr, &spawnPosition, &spawnDirection);
                                }
                                else
                                {
                                    NxShape *target = shape->ptr;
                                    Math::Vector4f point;
                                    spawnPosition = AsVector3fRef(actor->GetRandomPointInShape(&point.x, target));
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
        Vector3f cameraRight(*((Vector3 *)&Vector3f::UnitX()));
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
                acceleration = RotateWorldAccel(rotated, static_cast<const Quaternion &>(owner->GetOrientation()),
                                                params.worldAxisAcceleration);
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
                        Physics::ShapeRef *shape = RandomShape(actor);
                        if (shape == 0)
                            continue;
                        NxShape *nx = shape->ptr;
                        float volume = Physics::GetShapeVolume(nx);
                        float accumulated = (float)count * (volume / f4d4) + it->spawnAccumulator;
                        it->spawnAccumulator = accumulated;
                        if (accumulated > 1.0f)
                        {
                            unsigned int n = DAO_FloatToInt(it->spawnAccumulator);
                            it->spawnAccumulator = it->spawnAccumulator - (float)n;
                            for (unsigned int k = 0; k < n; ++k)
                            {
                                if (it->spawnOnSurface)
                                {
                                    actor->GetRandomPointAndNormalInShape(shape->ptr, &spawnPosition, &spawnDirection);
                                }
                                else
                                {
                                    NxShape *target = shape->ptr;
                                    Math::Vector4f point;
                                    spawnPosition = AsVector3fRef(actor->GetRandomPointInShape(&point.x, target));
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

// FUNCTION: 0x00553C90 GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::InitializeDrawBatch

// FUNCTION: 0x00553E50 GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::CreateDrawBatch

// FUNCTION: 0x008CC510
template <> int GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::GetKind()
{
    return 7;
}
