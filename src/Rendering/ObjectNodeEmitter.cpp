#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include "dao_x87.h"
#include "Graphics/Batch.h"
#include "GraphicsStructures/AgeMapKey.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/SplatObject.h"
#include "GraphicsStructures/SplatObjectVertexPool.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/ParticleVertexPool.h"
#include "Graphics/MaterialObjectInstance.h"
#include "StringMap.h"
#include "ECBase/ECString.h"
#include "Math/Float4.h"
#include "Math/VectorUA4f.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/Dependency.h"
#include "GraphicsStructures/EmitterRenderData.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Physics/PhysicsActor.h"

#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>

// 0x0046C760, instantiated in Object.cpp.
extern template __declspec(nothrow) void std::vector<GraphicsStructures::EmitterAttachmentShape>::_Tidy();

namespace Physics
{
unsigned char __cdecl GetShapeAllowEmitterSpawn(NxShape *shape);
float __cdecl GetShapeVolume(NxShape *shape);
} // namespace Physics

namespace Math
{
float __cdecl FastSqrt(float x);
}
extern const double DAT_00ADE210;
float __cdecl RandomUnitFloat();
float __cdecl RandomSignedUnitFloat();
extern unsigned int g_randomState;
extern Eclipse::IGraphicsInternal *g_graphics;

template <> std::vector<GraphicsStructures::Dependency *>::vector(size_type);
template <> __declspec(nothrow) void std::vector<GraphicsStructures::Dependency *>::_Tidy();

typedef StringMap<Math::VectorUA4f, ECBase::ECString> UserParamMap;

namespace GraphicsStructures
{
__forceinline bool IsExpired(const Splat &splat)
{
    if (splat.age < 0.0f)
        return true;
    return splat.inverseLife * splat.age >= 1.0;
}
} // namespace GraphicsStructures

// Preserve the executable's out-of-line library calls.
inline Math::Sphere::~Sphere()
{
}
inline Math::CollisionObject::~CollisionObject()
{
}

// FUNCTION: 0x0053DAD0
void *GraphicsStructures::ObjectNodeEmitter::GetExportValue(int tag, unsigned char *isObjectLevel)
{
    if (isObjectLevel != 0)
    {
        *isObjectLevel = 0;
    }
    switch (tag)
    {
    case 6:
        return &this->params.life;
    case 7:
        return &this->params.lifeRange;
    case 8:
        return &this->params.birthrate;
    case 9:
        return &this->params.birthrateRange;
    case 10:
        return &this->params.initialSpeed;
    case 11:
        return &this->params.initialSpeedRange;
    case 12:
        return &this->params.acceleration;
    case 13:
        return &this->params.gravityMultiplier;
    case 14:
        return &this->params.initialRotationSpeed;
    case 15:
        return &this->params.initialRotationSpeedRange;
    case 0x1f:
        return &this->params.rotationalAcceleration;
    case 16:
        return &this->params.spawnSpreadX;
    case 17:
        return &this->params.spawnSpreadY;
    case 18:
        return &this->params.movementSpreadX;
    case 19:
        return &this->params.movementSpreadY;
    case 20:
        return &this->params.invMovementSpreadUpdateDelay;
    case 21:
        return &this->params.scaleRange;
    case 22:
        return &this->params.targetAttraction;
    case 23:
        return &this->params.targetRadius;
    case 0x1c:
        return &this->params.ageMapColorMultiplier[0];
    case 0x1d:
        return &this->params.ageMapScaleXMultiplier;
    case 0x1e:
        return &this->params.ageMapScaleYMultiplier;
    case 0x20:
        return &this->params.worldAxisAcceleration.v;
    case 0x25:
        if (this->splatObject != 0)
        {
            return &this->splatObject->colourMultiplier[0];
        }
        return 0;
    default:
        return ObjectNode::GetExportValue(tag, isObjectLevel);
    }
}

// FUNCTION: 0x0053DC80
void GraphicsStructures::ObjectNodeEmitter::LockSplatBuffer()
{
    return splatObject->vertexPool->Lock();
}

// FUNCTION: 0x0053DC90
bool GraphicsStructures::ObjectNodeEmitter::UnlockSplatBuffer()
{
    return splatObject->vertexPool->Unlock();
}

// FUNCTION: 0x0053DCB0
void GraphicsStructures::ObjectNodeEmitter::FadeOut()
{
    if (distanceFade > 0.0f)
    {
        distanceFadeDirection = -1.0f;
    }
}

// FUNCTION: 0x0053DCD0
void GraphicsStructures::ObjectNodeEmitter::FadeIn()
{
    if (distanceFade < 1.0f)
    {
        distanceFadeDirection = 1.0f;
    }
}

// FUNCTION: 0x0053EB80
void GraphicsStructures::ObjectNodeEmitter::CollectResourceFootprint(void *context)
{
    int *ctx = static_cast<int *>(context);
    int saved = ctx[9];
    ctx[9] = 4;
    ObjectNode::CollectResourceFootprint(context);
    if (emitterBlueprint)
    {
        emitterBlueprint->CollectResourceFootprint(context);
    }
    ctx[9] = saved;
}

// FUNCTION: 0x0053EBC0
void GraphicsStructures::ObjectNodeEmitter::BuildUpdateContext(void *outContext, const float *v0, const float *v1,
                                                               const float *v2, const float *v3)
{
    float *o = (float *)outContext;
    *(__m128 *)(o + 4) = *(const __m128 *)v1;
    *(__m128 *)(o + 12) = *(const __m128 *)v3;
    *(__m128 *)(o + 8) = *(const __m128 *)v2;
    *(__m128 *)o = *(const __m128 *)v0;
    if (params.unk08 != 0 && (params.flags1 & 8) == 0)
    {
        *((unsigned char *)outContext + 0x40) = 1;
        *(__m128 *)((char *)outContext + 0x50) = inheritPosition.v;
        *(__m128 *)((char *)outContext + 0x60) = previousInheritPosition.v;
        o[0x70 / 4] = inheritRotation.x;
        o[0x74 / 4] = inheritRotation.y;
        o[0x78 / 4] = inheritRotation.z;
        o[0x7c / 4] = inheritRotation.w;
        o[0x80 / 4] = previousInheritRotationConjugate.x;
        o[0x84 / 4] = previousInheritRotationConjugate.y;
        o[0x88 / 4] = previousInheritRotationConjugate.z;
        o[0x8c / 4] = previousInheritRotationConjugate.w;
        return;
    }
    *((unsigned char *)outContext + 0x40) = 0;
}

// FUNCTION: 0x0053EC80
int GraphicsStructures::ObjectNodeEmitter::ComputeSpawnCount(const float *movement, float dt)
{
    int count = 0;
    if (dt < DAT_00ADE210)
    {
        dt = 0.0f;
    }
    if (emitType == 0)
    {
        if (params.birthrate > 0.0f)
        {
            if ((emitterBlueprint->flags130 & 4) != 0)
            {
                const float distanceSquared =
                    movement[0] * movement[0] + movement[1] * movement[1] + movement[2] * movement[2];
                params.spawnAccumulator = Math::FastSqrt(distanceSquared) + params.spawnAccumulator;
                float rate = RandomSignedUnitFloat() * params.birthrateRange + params.birthrate;
                if (rate > 0.0f)
                {
                    count = DAO_FloatToInt((*(volatile float *)&params.spawnAccumulator) * rate);
                    params.spawnAccumulator -= (unsigned)count / rate;
                }
            }
            else
            {
                if (params.birthrateRange != 0.0f)
                {
                    float expected = (RandomSignedUnitFloat() * params.birthrateRange + params.birthrate) * dt;
                    if (expected < 1.0f)
                    {
                        count = RandomUnitFloat() <= expected ? 1 : 0;
                    }
                    else
                    {
                        count = DAO_FloatToInt(expected);
                    }
                }
                else
                {
                    params.spawnAccumulator = (*(volatile float *)&params.spawnAccumulator) + dt;
                    count = DAO_FloatToInt(params.spawnAccumulator * params.birthrate);
                    if ((unsigned)count > 0)
                    {
                        params.spawnAccumulator = 0.0f;
                    }
                }
            }
        }
        else
        {
            params.spawnAccumulator = 0.0f;
        }
    }
    else if (emitType == 1 && b410)
    {
        count = DAO_FloatToInt(RandomSignedUnitFloat() * params.birthrateRange + params.birthrate);
        b410 = false;
    }
    return count;
}

// FUNCTION: 0x0053EE60
void GraphicsStructures::ObjectNodeEmitter::SubmitSplats(void *drawContext)
{
    SplatObject *splats = splatObject;
    if (splats != 0 && splats->arr.size != 0)
    {
        // +0 is the MaterialObjectManager::CreateInstance result
        // (SplatObject::SplatObject 0x00541C49)
        static_cast<Graphics::MaterialObjectInstance *>(splats->materialInstance)
            ->Render(splats->unk4, drawContext, (void *)1);
    }
}

// FUNCTION: 0x0053EE90
void GraphicsStructures::ObjectNodeEmitter::GetUserParamName(void *out)
{
    *static_cast<ECBase::ECString *>(out) = emitterBlueprint->wsD;
}

// FUNCTION: 0x0053EEB0
void GraphicsStructures::ObjectNodeEmitter::LoadLiveParametersFromBlueprint()
{
    unsigned char *dst = (unsigned char *)&this->params;
    memset(dst, 0, 0xe0);
    ObjectNodeEmitterBlueprint *bp = this->emitterBlueprint;
    memcpy(&this->params.flags0, &bp->flags130, 3);
    this->params.spawnAccumulator = 0.0f;
    this->params.birthrate = bp->birthrate;
    this->params.birthrateRange = bp->birthrateRange;
    this->params.life = bp->life;
    this->params.lifeRange = bp->lifeRange;
    this->params.initialSpeed = bp->initialSpeed;
    this->params.initialSpeedRange = bp->initialSpeedRange;
    this->params.acceleration = bp->acceleration;
    this->params.gravityMultiplier = bp->gravityMultiplier;
    __m128 *p3C0 = (__m128 *)&this->params.worldAxisAcceleration.v;
    *p3C0 = bp->worldAxisAcceleration;
    bp = this->emitterBlueprint;
    this->params.initialRotationSpeed = bp->initialRotationSpeed;
    this->params.initialRotationSpeedRange = bp->initialRotationSpeedRange;
    this->params.rotationalAcceleration = bp->rotationalAcceleration;
    this->params.spawnSpreadX = bp->spawnSpreadX;
    this->params.spawnSpreadY = bp->spawnSpreadY;
    this->params.movementSpreadX = bp->movementSpreadX;
    this->params.movementSpreadY = bp->movementSpreadY;
    this->params.invMovementSpreadUpdateDelay = bp->invMovementSpreadUpdateDelay;
    this->params.scaleRange = bp->scaleRange;
    this->params.unk04 = bp->unk16C;
    this->params.unk08 = bp->unk170;
    this->params.targetAttraction = bp->targetAttraction;
    this->params.targetRadius = bp->targetRadius;
    int *p39C = (int *)&this->params.ageMapColorMultiplier[0];
    p39C[0] = bp->ageMapColorMultiplier[0];
    p39C[1] = bp->ageMapColorMultiplier[1];
    p39C[2] = bp->ageMapColorMultiplier[2];
    p39C[3] = bp->ageMapColorMultiplier[3];
    bp = this->emitterBlueprint;
    this->params.ageMapScaleXMultiplier = bp->ageMapScaleXMultiplier;
    this->params.ageMapScaleYMultiplier = bp->ageMapScaleYMultiplier;
    __m128 *p3F0 = (__m128 *)&this->params.vC0.v;
    *p3F0 = bp->unk2E0;
    bp = this->emitterBlueprint;
    this->params.vD0.v = bp->unk2D0;
}

// FUNCTION: 0x0053F070
void GraphicsStructures::ObjectNodeEmitter::UpdateDistanceFade(float dt)
{
    if (distanceFadeDirection > 0.0f)
    {
        Graphics::IRenderableNode *node = static_cast<Graphics::IRenderableNode *>(this);
        unsigned int flags = node->flags;
        unsigned int cleared = flags & 0xfffffbffu;
        node->flags = cleared;
        if (cleared != flags)
        {
            node->SyncUmbraProperties(flags);
        }
        if (distanceFade < 1.0f)
        {
            distanceFade = dt + distanceFade;
        }
        if (distanceFade >= 1.0f)
        {
            distanceFadeDirection = 0.0f;
            distanceFade = 1.0f;
        }
    }
    else
    {
        if (distanceFadeDirection < 0.0f)
        {
            if (distanceFade > 0.0f)
            {
                distanceFade = distanceFade - dt;
            }
            if (!(distanceFade <= 0.0f))
            {
                return;
            }
            distanceFadeDirection = 0.0f;
            Graphics::IRenderableNode *node = static_cast<Graphics::IRenderableNode *>(this);
            distanceFade = 0.0f;
            unsigned int flags = node->flags;
            unsigned int set = flags | 0x400u;
            node->flags = set;
            if (set != flags)
            {
                node->SyncUmbraProperties(flags);
            }
        }
    }
}

// FUNCTION: 0x0053F980
void GraphicsStructures::ObjectNodeEmitter::Birth(float *outPositionAndVelocity, const float *position,
                                                  const float *direction, bool directionGiven)
{
    Math::Vector4f pos;
    Math::Vector4f vel;
    struct
    {
        Math::Vector4f mat, tmp;
    } work;
    Math::Vector4f scratch;
    pos.x = 0.0;
    pos.y = 0.0;
    pos.z = 0.0;

    vel.x = 0.0;
    vel.y = 0.0;
    vel.z = 0.0;
    if ((this->emitterBlueprint->flags130 & 0x40) != 0)
    {
        this->emitterBlueprint->SampleSpawnVolume(reinterpret_cast<Vector3 *>(&pos), reinterpret_cast<Vector3 *>(&vel));

        scratch.x = pos.x;
        scratch.y = pos.y;
        scratch.z = pos.z;
        scratch.w = 1.0;
        float *r = Math::Matrix4x4f::MultiplyVector4(&work.mat.x, reinterpret_cast<float *>(&worldMatrix), &scratch.x);
        work.tmp.x = r[0];
        work.tmp.y = r[1];
        work.tmp.z = r[2];
        work.tmp.w = r[3];
        work.tmp.NormalizeW();
        pos.v = work.tmp.v;
        float *rv = (float *)Quaternion::RotateVector((Vector3 *)&work.mat, (const Quaternion *)&this->worldRotation,
                                                      (const Vector3 *)&vel);
        vel.v = *(__m128 *)rv;
    }
    else
    {
        pos.v = *(const __m128 *)position;
        if (directionGiven)
        {
            vel.v = *(const __m128 *)direction;
        }
        else
        {
            float *r = Math::Matrix4x4f::MultiplyVector4(&work.mat.x, reinterpret_cast<float *>(&worldMatrix),
                                                         const_cast<float *>(&Math::Vector4f::UnitZW()->x));
            vel.NormalizedW(r);
        }
    }
    if ((this->emitterBlueprint->flags131 & 0x80) != 0)
    {
        scratch.v = _mm_sub_ps(this->params.v50.v, pos.v);
        float *r = (float *)Vector3::Normalized((Vector3 *)&work.mat, (const Vector3 *)&scratch);
        vel.v = *(__m128 *)r;
    }
    if (this->params.spawnSpreadX != 0.0)
    {
        g_randomState = g_randomState * 0x343fd + 0x269ec3;
        int r = (g_randomState >> 0x10) & 0x7fff;
        Vector3 *axis = Vector3::UnitX();
        float scale = (float)((double)r * 6.103701889514923e-05 - 1.0) * this->params.spawnSpreadX;
        float *rr = (float *)Vector3::RotateAboutAxis(
            (Vector3 *)&scratch, (const Vector3 *)&vel,
            Quaternion::RotateVector((Vector3 *)&work.mat, (const Quaternion *)&this->worldRotation, axis), scale);
        vel.v = *(__m128 *)rr;
    }
    if (this->params.spawnSpreadY != 0.0)
    {
        g_randomState = g_randomState * 0x343fd + 0x269ec3;
        int r = (g_randomState >> 0x10) & 0x7fff;
        Vector3 *axis = Vector3::UnitY();
        float scale = (float)((double)r * 6.103701889514923e-05 - 1.0) * this->params.spawnSpreadY;
        float *rr = (float *)Vector3::RotateAboutAxis(
            (Vector3 *)&scratch, (const Vector3 *)&vel,
            Quaternion::RotateVector((Vector3 *)&work.mat, (const Quaternion *)&this->worldRotation, axis), scale);
        vel.v = *(__m128 *)rr;
    }
    g_randomState = g_randomState * 0x343fd + 0x269ec3;
    {
        int r = (g_randomState >> 0x10) & 0x7fff;
        float speed = (float)((double)r * 6.103701889514923e-05 - 1.0) * this->params.initialSpeedRange +
                      this->params.initialSpeed;
        scratch.x = speed;
        scratch.y = speed;
        scratch.z = speed;
        vel.v = _mm_mul_ps(scratch.v, vel.v);
    }
    if ((this->emitterBlueprint->flags131 & 8) != 0)
    {
        float dt = g_graphics->frameSeconds;
        scratch.v = _mm_sub_ps(this->inheritPosition.v, this->previousInheritPosition.v);
        float *dv = (float *)Vector3::DivideScalar(&work.mat, &scratch, dt);
        __m128 result = _mm_add_ps(*(__m128 *)dv, vel.v);
        _mm_store_ps(outPositionAndVelocity, pos.v);
        _mm_store_ps(outPositionAndVelocity + 4, result);
    }
    else
    {
        *(__m128 *)outPositionAndVelocity = pos.v;
        *(__m128 *)(outPositionAndVelocity + 4) = vel.v;
    }
}

// FUNCTION: 0x00540300
void GraphicsStructures::ObjectNodeEmitter::UpdateParentTransform()
{
    ObjectNode *parent = 0;
    Object *node = this->owner;
    unsigned size;
    bool found;
    do
    {
        ECBase::ECDynArray<Dependency *> *deps = &node->dependencies;
        unsigned i = 0;
        size = deps->size();
        found = false;
        do
        {
            if (i >= size)
                break;
            Dependency *dep = (*deps)[i];
            if (dep && dep->IsObjectAttachment() && dep->targetNode)
            {
                parent = dep->targetNode;
                node = parent->owner;
                found = true;
            }
            ++i;
        } while (found != true);
    } while (found == true);
    if (parent != 0)
    {
        parent->GetWorldTranslationXYZ(&inheritPosition.x);
        parent->GetWorldRotation(&inheritRotation.x);
    }
    else
    {
        inheritPosition.v = *reinterpret_cast<const __m128 *>(&Vector3::Zero());
        const Math::VectorUA4f &u = *Math::VectorUA4f::UnitW();
        inheritRotation.x = u.x;
        inheritRotation.y = u.y;
        inheritRotation.z = u.z;
        inheritRotation.w = u.w;
    }
}

// FUNCTION: 0x005411B0
void GraphicsStructures::ObjectNodeEmitter::UpdateSplats(float dt)
{
    if (!splatObject)
        return;

    float delta = 0.0f;
    float lastFrame = 1.0f;
    unsigned int count = splatObject->arr.size;
    unsigned char holdLastFrame = 0;
    if (count > 0)
    {
        const ObjectNodeEmitterBlueprint *blueprint = emitterBlueprint;
        if (blueprint->splat.flip.flag0)
        {
            holdLastFrame = blueprint->splat.flip.flag8;
            unsigned int numFrames =
                (unsigned int)blueprint->splat.flip.flag2 * (unsigned int)blueprint->splat.flip.flag1;
            float frames = (float)numFrames;
            delta = blueprint->splat.flip.unk4 * dt / frames;
            lastFrame = frames / (float)(numFrames + 1);
        }

        unsigned int i = 0;
        while (i < count)
        {
            Splat *splat = &splatObject->arr[i];
            if (splat->age >= 0.0f)
                splat->age = static_cast<volatile float &>(splat->age) + dt;

            if (IsExpired(*splat))
            {
                splatObject->vertexPool->ReleaseSlot(splat->poolSlot);
                RemoveAt(i, &splatObject->arr);
                --i;
                --count;
            }
            else
            {
                if (holdLastFrame && float(static_cast<volatile float &>(splat->flipbookPosition) + delta) >= 1.0f)
                    splat->flipbookPosition = lastFrame;
                else
                    splat->flipbookPosition = splat->flipbookPosition + static_cast<volatile float &>(delta);
            }
            ++i;
        }
    }
}

// FUNCTION: 0x005413E0
void GraphicsStructures::ObjectNodeEmitter::SetUserParameters(void *userParameterMap)
{
    ECBase::ECString key;
    ECBase::ECString *src = &emitterBlueprint->wsD;
    key = *src;
    if (key.length() > 0)
    {
        UserParamMap *m = static_cast<UserParamMap *>(userParameterMap);
        UserParamMap::ConstCursor copy = m->FUN_004C5BF0(key);
        if (copy.second)
        {
            Graphics::MaterialObjectInstance *instance = materialInstance;
            if (!instance)
                return;
            materialInstance->SetParameter(L"mml_vUserColorMultiplier", m->GetValueOrDefault(copy), false);
        }
    }
}

// FUNCTION: 0x005414E0
GraphicsStructures::ObjectNodeEmitter::~ObjectNodeEmitter()
{
    if (updateTask)
        delete updateTask;
    if (splatObject)
        delete reinterpret_cast<EmitterRenderData *>(splatObject);
}

// FUNCTION: 0x00541610
Graphics::IBaseObject *GraphicsStructures::ObjectNodeEmitter::GetOwnerObject()
{
    return owner;
}

// FUNCTION: 0x00541E00
GraphicsStructures::ObjectNodeEmitter::ObjectNodeEmitter(Object *owner, ObjectNodeBlueprint *blueprint)
    : ObjectNode(owner, blueprint), boundsMin(0.0f, 0.0f, 0.0f), boundsMax(0.0f, 0.0f, 0.0f), emitterBlueprint(0),
      b410(false), emitType(0), targetNode(0), previousWorldPosition(0.0f, 0.0f, 0.0f), worldPosition(0.0f, 0.0f, 0.0f),
      inheritPosition(0.0f, 0.0f, 0.0f), previousInheritPosition(0.0f, 0.0f, 0.0f),
      worldRotation(0.0f, 0.0f, 0.0f, 1.0f), inheritRotation(0.0f, 0.0f, 0.0f, 1.0f),
      previousInheritRotationConjugate(0.0f, 0.0f, 0.0f, 1.0f), b4c0(false), shapes(0), f4d4(0), splatObject(0),
      b4dc(false), opacity(1), manager(0), index(0), distanceFade(1), distanceFadeDirection(0)
{
    Math::Vector4f *__restrict lower = &boundsMin;
    Math::Vector4f *upper = &boundsMax;
    {
        Vector3f t(Vector3(-s_infinity, -s_infinity, -s_infinity));
        lower->v = *(const __m128 *)&t;
    }
    {
        Vector3f t(Vector3(s_infinity, s_infinity, s_infinity));
        upper->v = *(const __m128 *)&t;
    }
    b4ec = false;
    updateTask = new EmitterUpdateTask(this);
}

// FUNCTION: 0x005420F0
bool GraphicsStructures::ObjectNodeEmitter::BindToPhysicsShapes(void *actor, bool spawnOnSurface,
                                                                bool useNormalForVelocity)
{
    Physics::PhysicsActor *physActor = static_cast<Physics::PhysicsActor *>(actor);
    bool bound = false;
    if (physActor != 0)
    {
        unsigned int count = physActor->shapes.size();
        for (unsigned int i = 0; i < count; ++i)
        {
            NxShape *shape = physActor->shapes[i];
            if (shape != 0 && Physics::GetShapeAllowEmitterSpawn(shape))
            {
                unsigned int bindingIndex = shapes.size();
                shapes.ResizeZeroFilled(bindingIndex + 1);
                shapes[bindingIndex].actor = actor;
                shapes[bindingIndex].unk4 = 0.0f;
                shapes[bindingIndex].spawnOnSurface = spawnOnSurface;
                shapes[bindingIndex].useNormalForVelocity = useNormalForVelocity;
                f4d4 += Physics::GetShapeVolume(shape);
                bound = true;
                b4c0 = true;
            }
        }
    }
    return bound;
}

// FUNCTION: 0x005422D0
void GraphicsStructures::ObjectNodeEmitter::ResolveAttachPose(Object *parentObject)
{
    typedef ECBase::ECDynArray<Dependency *> Dependencies;
    Dependencies deps;
    Dependencies *dp = &deps;
    if (parentObject)
    {
        *dp = parentObject->dependencies;
    }
    else
    {
        *dp = owner->dependencies;
    }
    unsigned int count = deps.size();
    unsigned int i = 0;
    if (count > 0)
    {
        do
        {
            Dependency *dep = *deps.GetOrDefault(i);
            if (dep != 0 && dep->IsObjectAttachment())
            {
                ObjectNode *node = dep->targetNode;
                if (node != 0)
                {
                    if (parentObject == 0)
                    {
                        this->ResolveAttachPose(node->owner);
                    }
                    else
                    {
                        node->GetWorldTranslationXYZ((float *)&this->inheritPosition);
                        node->GetWorldRotation((float *)&this->inheritRotation);
                    }
                    return;
                }
            }
            ++i;
        } while (i < count);
    }
    inheritPosition.v = *reinterpret_cast<const __m128 *>(&Vector3::Zero());
    const float *u = &Math::VectorUA4f::UnitW()->x;
    ((float *)&this->inheritRotation)[0] = u[0];
    ((float *)&this->inheritRotation)[1] = u[1];
    ((float *)&this->inheritRotation)[2] = u[2];
    ((float *)&this->inheritRotation)[3] = u[3];
}

// FUNCTION: 0x00542440
void GraphicsStructures::ObjectNodeEmitter::UpdateMotionFrames(bool resetPrevious)
{
    _mm_store_ps(&previousWorldPosition.x, worldPosition.v);
    previousInheritPosition.v = inheritPosition.v;
    volatile Quaternion *ir = &inheritRotation;
    Quaternion tmp;
    Quaternion *c = inheritRotation.Conjugate(&tmp);
    volatile Quaternion &conjugate = previousInheritRotationConjugate;
    conjugate.x = c->x;
    conjugate.y = c->y;
    conjugate.z = c->z;
    conjugate.w = c->w;
    if ((static_cast<ObjectNodeEmitterBlueprint *volatile &>(emitterBlueprint)->flags131 & 0x40) != 0)
    {
        if (targetNode != 0)
        {
            static_cast<ObjectNode *volatile &>(targetNode)->GetWorldTranslationXYZ(&params.v50.x);
        }
    }
    static_cast<ObjectNode *>(this)->GetWorldTranslationXYZ(&worldPosition.x);
    volatile Quaternion *wr = &worldRotation;
    GetWorldRotation((float *)wr);
    switch (params.unk08)
    {
    case 1:
        inheritPosition.v = worldPosition.v;
        ir->x = wr->x;
        ir->y = wr->y;
        ir->z = wr->z;
        ir->w = wr->w;
        break;
    case 2:
        parent->GetWorldTranslationXYZ((float *)&inheritPosition);
        parent->GetWorldRotation((float *)ir);
        break;
    case 3: {
        ObjectNode *p = parent;
        while (p->parent)
        {
            p = p->parent;
        }
        p->GetWorldTranslationXYZ((float *)&inheritPosition);
        p->GetWorldRotation((float *)ir);
        break;
    }
    case 4:
        ResolveAttachPose(0);
        break;
    case 5:
        UpdateParentTransform();
        break;
    }
    if (resetPrevious)
    {
        previousWorldPosition.v = worldPosition.v;
        previousInheritPosition.v = inheritPosition.v;
        c = inheritRotation.Conjugate(&tmp);
        conjugate.x = c->x;
        conjugate.y = c->y;
        conjugate.z = c->z;
        conjugate.w = c->w;
    }
}

static __forceinline float SplatPercentLifeElapsed(const GraphicsStructures::Splat &particle)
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

static __forceinline unsigned PackSplatColor(const Math::PointUA4f &color)
{
    unsigned alpha = DAO_FloatToInt(color.w);
    unsigned red = DAO_FloatToInt(color.x);
    unsigned green = DAO_FloatToInt(color.y);
    unsigned blue = DAO_FloatToInt(color.z);
    return (((((alpha << 8) | (red & 255)) << 8) | (green & 255)) << 8) | (blue & 255);
}

// FUNCTION: 0x00540090
void GraphicsStructures::ObjectNodeEmitter::FillSplats()
{
    if (!emitterBlueprint->splat.spawnOnContact || !(splatObject->arr.size > 0))
        return;

    splatObject->unk4->SetFirstVertex(0);
    splatObject->unk4->SetMinVertexIndex(splatObject->vertexPool->GetFirstVertex());
    splatObject->unk4->SetVertexCount(splatObject->vertexPool->GetVertexCount());
    splatObject->unk4->SetStartIndex(splatObject->vertexPool->GetFirstIndex());
    splatObject->unk4->SetElementCount(splatObject->vertexPool->GetIndexCount());

    if (!emitterBlueprint->splat.list.InlineSize())
        return;

    unsigned count = splatObject->arr.size;
    Math::PointUA4f color(0.0f, 0.0f, 0.0f, 0.0f);
    for (unsigned i = 0; i < count; ++i)
    {
        SplatObject *object = splatObject;
        Splat &particle = object->arr[i];
        float age = SplatPercentLifeElapsed(particle);
        float scaleX, scaleY;
        emitterBlueprint->EvaluateAgeMap(color, &scaleX, &scaleY, &emitterBlueprint->splat.list, age,
                                         *reinterpret_cast<const Math::PointUA4f *>(object->colourMultiplier), 1.0f,
                                         1.0f, 1.0f);
        reinterpret_cast<Math::Vector4f &>(color).Saturate();
        *reinterpret_cast<Math::Float4 *>(&color) = reinterpret_cast<Math::Vector4f &>(color).Scaled(255.0f);
        unsigned argb = PackSplatColor(color);
        splatObject->vertexPool->SetSlotColor(particle.poolSlot, argb, particle.flipbookPosition);
    }
}
