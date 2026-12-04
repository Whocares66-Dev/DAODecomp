// The original translation unit of the object 0x0053EB80..0x00542610 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32
#define WIN32
#endif
#include "GraphicsStructures/EmitterUpdateTask.h"
#include <limits>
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
#include "GraphicsStructures/SpriteParticle.h"
#include "Physics/IPhysicsScene.h"
#include "Graphics/ISceneInstance.h"
#include "Math/CollisionOutputParameter.h"
#include "Math/Vector3.h"
#include "Math/Vector3f.h"
#include <math.h>
#include <NxPhysics.h>
#include "GraphicsStructures/EmitterParameters.h"
#include "Quaternion.h"
#include <intrin.h>
#include "GraphicsStructures/SpawnVolumeMesh.h"
#include "Math/Vector4f.h"
#include "GraphicsStructures/SpawnVolume.h"
#include <vector>
#include "GraphicsStructures/Array.h"

namespace GraphicsStructures
{
template <> Splat &Array<Splat>::operator[](unsigned int index);

template <> inline __declspec(noinline) Vector3 &Array<Vector3>::operator[](unsigned int index)
{
    return data[index];
}

} // namespace GraphicsStructures

#include "GraphicsStructures/TriangleIndices16.h"
#include "Graphics/GraphicsDriver.h"
#include "ECBase/ECDynArray.h"
#include "Graphics/MaterialTextureDeclaration.h"
#include "Animation/ModelAnimation.h"
#include <string>
#include <string.h>
#include "Graphics/MaterialObjectManager.h"
#include <new>
#include <stdlib.h>
#include "GraphicsStructures/EmitterSplatParameters.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Math/PointUA4f.h"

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

namespace Math
{
float FastSqrtNoRefine(float);

}

extern const double g_randomScale15;

extern const double g_particleGravity;

extern const float DAT_00AFA650;

namespace GraphicsStructures
{
extern unsigned int ParticleRandomSeedSpread;

}

extern unsigned g_randomState;

namespace Renderer
{
struct VertexStream
{
    unsigned int index, offset, baseVertex, stride;
};

} // namespace Renderer

template __declspec(noinline) std::vector<Renderer::VertexStream>::vector(size_type);

template __declspec(noinline) std::vector<Renderer::VertexStream>::~vector();

namespace D3DDriver
{
unsigned int GetVertexElementTypeSize(int);

}

#include "Achievement.h"
#include "CScriptEvent.h"
#include "SaveGame.h"
#include "AnimationEvent.h"
#include "AddInItem.h"
#include "AddInRecord.h"
#include "CCModule.h"
#include "ConversationRecord.h"
#include "CreatureProperty.h"
#include "CSAreaList.h"
#include "DADM/PacketBuffer.h"
#include "GameModePartyPicker.h"
#include "GameModeRequest.h"
#include "EC/Cutscene/Actor.h"
#include "Graphics/MaterialShader.h"
#include "GraphicsStructures/ModelExport.h"
#include "GraphicsStructures/SpeedTreeForest.h"
#include "GUI/GUIPaperdoll.h"
#include "GUI/GUIScreenshotInfo.h"
#include "GUI/HeadPreset.h"
#include "HttpManager.h"
#include "LockerDownloadRequest.h"
#include "MapLocationConnection.h"
#include "MapTrailPoint.h"
#include "Multithreading/SynchSafePointer.h"
#include "Graphics/Material.h"
#include "Graphics/MaterialState.h"
#include "GraphicsStructures/Mesh.h"
#include "GraphicsStructures/Morph.h"
#include "Multithreading/TaskQueue.h"
#include "Offer.h"
#include "Online/DatedRecord.h"
#include "CameraControllerExplore.h"
#include "PartyMemberRecord.h"
#include "TintBlock.h"
#include "PRCDownloadingContent.h"
#include "PrereqItem.h"
#include "Resources.h"
#include "RIMTreeManager.h"
#include "ScriptVariableTable.h"
#include "SmartData/Attribute.h"
#include "TlkString.h"
#include "VfxManager.h"
#include "Animation/BlendNode.h"
#include "Animation/ClipContribution.h"
#include "GraphicsStructures/ExportValue.h"
#include "Multithreading/Thread.h"
#include "Renderer/FrameBufferFilter.h"
#include <utility>
#include "ECBase/ECDynArrayOps.h"
#include "AbilityInstance.h"

class Alert;

class ArmyInfo;

class CCVisualEffect;

class Command;

class SaveFileInfo;

class IconFloaty;

class MessageFloaty;

class OffscreenIndicatorFloaty;

class ActionBarFloaty;

class StatsFloaty;

class SoundEventInstance;

class DebugWorldSpaceTextFloaty;

class PartyTacticEntry;

class PRCOffer;

class CGameEffect;

class SubAction;

namespace EC
{
class ChunkViewer;

}

namespace Graphics
{
class MaterialBuilderTemp;

}

namespace GraphicsStructures
{
class Mesh;

class ObjectBlueprint;

class ObjectNodeCrust;

class StreamDataXMLBuilder;

class XMLBuilder;

} // namespace GraphicsStructures

namespace Multithreading
{
class Thread;

}

namespace Renderer
{
struct LightState;

}

namespace Physics
{
template <class T> class PhysicsNxActorVariableSet;

template <class T> class PhysicsNxClothVariableSet;

} // namespace Physics

using ECBase::ECDynArray;

using ECBase::ECString;

using Multithreading::TaskQueue;

using SmartData::Attribute;

typedef Attribute<AbilityInstance *, SmartData::PointerMemberLookup> AbilityAttribute;

typedef Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> BlueprintPointer;

typedef Multithreading::SynchSafePointer<Graphics::MaterialShader> ShaderPointer;

typedef Multithreading::SynchSafePointer<GraphicsStructures::Mesh> MeshPointer;

typedef std::pair<int, int> Resolution;

typedef std::pair<unsigned int, float> LodBand;

typedef std::pair<unsigned int, unsigned int> IdPair;

typedef VfxManager::KeptEffect VisualEffectEntry;

typedef std::pair<ECString, ECString> StringPair;

typedef GraphicsStructures::EmitterAttachmentShape AttachmentShape;

typedef GraphicsStructures::ExportValue ExportValue;

// The executable calls these VC8 vector members out of line.
template <> std::vector<ECString>::~vector();

template <> std::vector<Graphics::MaterialTextureDeclaration>::~vector();

template <>
std::vector<Graphics::MaterialTextureDeclaration> &std::vector<Graphics::MaterialTextureDeclaration>::operator=(
    const std::vector<Graphics::MaterialTextureDeclaration> &other);

template <>
std::vector<Attribute<TlkString> > &std::vector<Attribute<TlkString> >::operator=(
    const std::vector<Attribute<TlkString> > &other);

template <> std::vector<PrereqItem> &std::vector<PrereqItem>::operator=(const std::vector<PrereqItem> &other);

template <> std::pair<unsigned int, float>::pair();

template <> void std::vector<Resources>::resize(size_type, Resources);

template <> void std::vector<unsigned int>::push_back(const unsigned int &value);

template <> std::vector<BlueprintPointer>::iterator std::vector<BlueprintPointer>::erase(iterator first, iterator last);

template <> bool std::operator==(const std::vector<Attribute<ECString> > &, const std::vector<Attribute<ECString> > &);

// Preserve the executable's out-of-line library calls.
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
    EmitterUpdateContext *ctx = (EmitterUpdateContext *)outContext;
    *(__m128 *)&ctx->vectors[1] = *(const __m128 *)v1;
    *(__m128 *)&ctx->vectors[3] = *(const __m128 *)v3;
    *(__m128 *)&ctx->vectors[2] = *(const __m128 *)v2;
    *(__m128 *)&ctx->vectors[0] = *(const __m128 *)v0;
    if (params.alignmentMode != 0 && (params.flags1 & 8) == 0)
    {
        ctx->inheritsMotion = 1;
        ctx->inheritPosition.v = inheritPosition.v;
        ctx->previousInheritPosition.v = previousInheritPosition.v;
        ctx->inheritRotation.x = inheritRotation.x;
        ctx->inheritRotation.y = inheritRotation.y;
        ctx->inheritRotation.z = inheritRotation.z;
        ctx->inheritRotation.w = inheritRotation.w;
        ctx->previousInheritRotationConjugate.x = previousInheritRotationConjugate.x;
        ctx->previousInheritRotationConjugate.y = previousInheritRotationConjugate.y;
        ctx->previousInheritRotationConjugate.z = previousInheritRotationConjugate.z;
        ctx->previousInheritRotationConjugate.w = previousInheritRotationConjugate.w;
        return;
    }
    ctx->inheritsMotion = 0;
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
            ->Render(splats->drawBatch, drawContext, 1);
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
    *p3C0 = bp->worldAxisAcceleration.simd;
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
    this->params.orientationMode = bp->orientationMode;
    this->params.alignmentMode = bp->alignmentMode;
    this->params.targetAttraction = bp->targetAttraction;
    this->params.targetRadius = bp->targetRadius;
    int *p39C = (int *)&this->params.ageMapColorMultiplier[0];
    const int *c1E4 = (const int *)&bp->ageMapColorMultiplier;
    p39C[0] = c1E4[0];
    p39C[1] = c1E4[1];
    p39C[2] = c1E4[2];
    p39C[3] = c1E4[3];
    bp = this->emitterBlueprint;
    this->params.ageMapScaleXMultiplier = bp->ageMapScaleXMultiplier;
    this->params.ageMapScaleYMultiplier = bp->ageMapScaleYMultiplier;
    __m128 *p3F0 = (__m128 *)&this->params.vC0.v;
    *p3F0 = bp->defaultTangent.simd;
    bp = this->emitterBlueprint;
    this->params.vD0.v = bp->defaultNormal.simd;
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

// FUNCTION: 0x0053F380
float GraphicsStructures::SpriteParticle::GetPercentLifeElapsed()
{
    float zero = 0.0f;
    float r;
    if (inverseLife == -1.0f)
        r = zero;
    else if (age < zero)
        r = 1.0f;
    else
    {
        float elapsed = age;
        double p = elapsed * inverseLife;
        if (p >= 1.0f)
            r = 1.0f;
        else
            r = (float)p;
    }
    return r;
}

// Preserve the out-of-line axis vector accessors used by InitOrientation.
#pragma inline_depth(0)
#pragma inline_depth(255)

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
bool GraphicsStructures::SpawnVolumeMesh::vf04()
{
    return true;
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
        float *r = Math::Matrix4x4f::MultiplyVector4(&work.mat.x, worldMatrix.m, &scratch.x);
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
            float *r = Math::Matrix4x4f::MultiplyVector4(&work.mat.x, worldMatrix.m,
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
        Vector3 *axis = ((Vector3 *)&Vector3f::UnitX());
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

// FUNCTION: 0x0053FF80
GraphicsStructures::AgeMapKey::AgeMapKey() : color(0.0f, 0.0f, 0.0f, 0.0f)
{
    percentLifeElapsed = 0.0f;
    inverseGapFromPrevious = 0.0f;
    color = Math::PointUA4f::GetOrigin();
    scaleX = 1.0f;
    scaleY = 1.0f;
}

// From
// src/Rendering/0x00540010_GraphicsStructures_EmitterRenderData_EmitterRenderData.cpp
// FUNCTION: 0x00540010
GraphicsStructures::EmitterRenderData::~EmitterRenderData()
{
    Graphics::GetSubmitDriver()->DestroyBatch((Graphics::Batch *)unk4);
    if (first)
        delete first;
    if (second)
        delete second;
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

    splatObject->drawBatch->SetFirstVertex(0);
    splatObject->drawBatch->SetMinVertexIndex(splatObject->vertexPool->GetFirstVertex());
    splatObject->drawBatch->SetVertexCount(splatObject->vertexPool->GetVertexCount());
    splatObject->drawBatch->SetStartIndex(splatObject->vertexPool->GetFirstIndex());
    splatObject->drawBatch->SetElementCount(splatObject->vertexPool->GetIndexCount());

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
        Math::Vector4f &colorVec = reinterpret_cast<Math::Vector4f &>(color);
        colorVec.Saturate();
        color = reinterpret_cast<const Math::PointUA4f &>(static_cast<const Math::Float4 &>(colorVec.Scaled(255.0f)));
        unsigned argb = PackSplatColor(color);
        splatObject->vertexPool->SetSlotColor(particle.poolSlot, argb, particle.flipbookPosition);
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
        inheritPosition.v = Vector3f::Zero().simd;
        const Math::VectorUA4f &u = *Math::VectorUA4f::UnitW();
        inheritRotation.x = u.x;
        inheritRotation.y = u.y;
        inheritRotation.z = u.z;
        inheritRotation.w = u.w;
    }
}

// From src/Core/0x005404E0_ECBase_ECDynArray_RemoveAt.cpp
// FUNCTION: 0x005404E0
void GraphicsStructures::ObjectNodeEmitter::RemoveAt(unsigned int index,
                                                     GraphicsStructures::Array<GraphicsStructures::Splat> *array)
{
    // 0x50: a splat's size (Splat has no definition yet)
    unsigned int n = array->size - 1;
    if (index != n)
    {
        memmove(&(*array)[index], &(*array)[index + 1], (array->size - index) * 0x50 - 0x50);
    }
    array->SetSize(n);
}

namespace GraphicsStructures
{
template <> Array<Vector3>::~Array() throw();

template <> Array<Vector3f>::~Array() throw();

} // namespace GraphicsStructures

namespace
{
__forceinline int Random15()
{
    g_randomState = g_randomState * 0x343fd + 0x269ec3;
    return (g_randomState >> 16) & 0x7fff;
}

__forceinline Vector3f Add(const Vector3f &a, const Vector3f &b)
{
    return Vector3f(_mm_add_ps(a.simd, b.simd));
}

__forceinline Vector3f Negated(const Vector3f &a)
{
    float x = -a.x;
    float y = -a.y;
    float z = -a.z;
    return Vector3f(x, y, z);
}

__forceinline Vector3f Scaled(const Vector3f &axis, float factor)
{
    return Vector3f(axis.x * factor, axis.y * factor, axis.z * factor);
}

// The ray end points are unnamed temporaries (they share stack slots with
// columnOrigin and the scaled column step, as in the original frame). The
// volatile store keeps z, and with it y, in a float temporary until x has been
// written, which is the order the original stores them in.
__forceinline Vector3f RayPoint(const Vector3f &p, double dz)
{
    float y = p.y;
    float z;
    // HACK(0x005405E0): volatile store restores the original y/z float staging (see the comment above)
    const_cast<volatile float &>(z) = (float)(p.z + dz);
    return Vector3f(p.x, y, z);
}

__forceinline Vector3 &CopyVector3(Vector3 &dst, const Vector3 &src)
{
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
    return dst;
}

__forceinline void IncludeHeight(float &maximum, float &difference, const Vector3 &center, const Vector3 &neighbor)
{
    difference = (float)fabs(neighbor.z - center.z);
    if (!(maximum > difference))
        maximum = difference;
}

} // namespace

// FUNCTION: 0x005405E0
void GraphicsStructures::ObjectNodeEmitter::SpawnSplat(SpriteParticle *particle)
{
    // HACK(0x005405E0): a __restrict copy of this tells c2 the blueprint load cannot alias g_randomState, so the
    // post-RA scheduler drops its WAR edge to the state store and issues it after the imul, as the original does.
    ObjectNodeEmitter *__restrict self = this;
    ObjectNodeEmitterBlueprint *blueprint = self->emitterBlueprint;

    float sine, cosine;
    float angle = (float)(Random15() * 6.103701889514923e-05 - 1.0) * blueprint->splat.rotationRange;
    DAO_SinCos(angle, &sine, &cosine);
    float negSine = -sine;
    Vector3f columnAxis(cosine, negSine, 0.0f);
    Vector3f rowAxis(negSine, -cosine, 0.0f);
    float columnStep = blueprint->splat.width / (unsigned)(blueprint->splat.gridColumns - 1);
    float rowStep = blueprint->splat.height / (unsigned)(blueprint->splat.gridRows - 1);
    Vector3f columnOrigin = Scaled(Negated(columnAxis), (float)(blueprint->splat.width * 0.5));
    Vector3f rowOrigin = Scaled(Negated(rowAxis), (float)(blueprint->splat.height * 0.5));

    Array<Vector3f> points(0);
    points.SetSize(blueprint->splat.gridColumns * blueprint->splat.gridRows);
    Array<Vector3> hits(0);
    hits.SetSize(blueprint->splat.gridColumns * blueprint->splat.gridRows);
    Vector3f columnScale(columnStep, columnStep, columnStep);
    columnAxis.simd = _mm_mul_ps(columnAxis.simd, columnScale.simd);
    Vector3f rowScale(rowStep, rowStep, rowStep);
    rowAxis.simd = _mm_mul_ps(rowAxis.simd, rowScale.simd);
    unsigned index = 0;
    unsigned y = 0;
    // HACK(0x005405E0): both arms are the same and are merged after register allocation, which also deletes the
    // test on cosine, so this emits only the loop guard. The test is one extra reference to cosine at stack-packing
    // time (cosine 5 > sine 4), which puts cosine at esp+0x48 and sine at esp+0x50 as in the original.
    if (reinterpret_cast<int &>(cosine)) // HACK(0x005405E0): phantom test, removed with the merged arms
    {
        if (y >= (unsigned)blueprint->splat.gridRows)
            goto gridDone;
    }
    else
    {
        if (y >= (unsigned)blueprint->splat.gridRows)
            goto gridDone;
    }
    do
    {
        Vector3f scaled = Scaled(rowAxis, (float)y);
        Vector3f row;
        row = Add(scaled, Add(rowOrigin, Vector3f(particle->position)));
        for (unsigned x = 0; x < (unsigned)blueprint->splat.gridColumns; ++x, ++index)
        {
            Vector3f point;
            point = Add(Add(columnOrigin, Scaled(columnAxis, (float)x)), row);
            points[index].simd = point.simd;
        }
    } while (++y < (unsigned)blueprint->splat.gridRows);
gridDone:

    unsigned i = 0;
    Physics::IPhysicsScene *scene = static_cast<Physics::IPhysicsScene *>(owner->GetScene()->GetPhysicsScene(0));
    Math::CollisionOutputParameter collisionResult;
    for (; i < points.size; ++i)
    {
        const Vector3f &point = points[i];
        if (scene->RaycastClosestSegment(&collisionResult, &static_cast<const Vector3f &>(RayPoint(point, 2.0)).x,
                                         &static_cast<const Vector3f &>(RayPoint(point, -1.75)).x, 0x20, false))
        {
            Vector3 hit(collisionResult.point.x, collisionResult.point.y, collisionResult.point.z);
            CopyVector3(hits[i], hit).z += 0.05f;
            continue;
        }
        const Vector3f &up = Vector3f::UnitZ();
        Vector3 down(-up.x, -up.y, -up.z);
        if (scene->RaycastClosestRay(&collisionResult, &static_cast<const Vector3f &>(RayPoint(point, 3.0)).x, &down.x,
                                     ~0u, 0x20))
        {
            Vector3 hit(collisionResult.point.x, collisionResult.point.y, collisionResult.point.z);
            CopyVector3(hits[i], hit).z += 0.05f;
        }
        else
        {
            Vector3 &out = hits[i];
            out.x = point.x;
            out.y = point.y;
            out.z = s_infinity;
        }
    }

    unsigned slot;
    float *vertex = static_cast<float *>(splatObject->vertexPool->AllocateSlot(&slot));

    if (vertex)
    {
        unsigned columns = blueprint->splat.gridColumns;
        unsigned rows = blueprint->splat.gridRows;
        index = 0;
        float step = columnStep > rowStep ? columnStep : rowStep;
        // HACK(0x005405E0): the vertex-loop row counter reuses rowStep's storage (dead after the line above;
        // the original packs both into one slot). As one symbol rowStep is no longer the later of the two Steps in
        // c2's stack-symbol list, so columnStep keeps the step slot with the compare written in the original's order.
        unsigned &y = reinterpret_cast<unsigned &>(rowStep);
        y = 0;
        float threshold = (float)(step * 0.75);
        for (; y < rows; ++y)
        {
            for (unsigned x = 0; x < columns; ++x, ++index)
            {
                const Vector3 &hit = hits[index];
                float maximum = 0.0f;
                float difference;
                if (y > 0)
                {
                    IncludeHeight(maximum, difference, hit, hits[(y - 1) * columns + x]);
                    if (x < columns - 1)
                        IncludeHeight(maximum, difference, hit, hits[(y - 1) * columns + x + 1]);
                }
                if (y < rows - 1)
                {
                    IncludeHeight(maximum, difference, hit, hits[(y + 1) * columns + x]);
                    if (x > 0)
                        IncludeHeight(maximum, difference, hit, hits[(y + 1) * columns + x - 1]);
                }
                if (x > 0)
                {
                    IncludeHeight(maximum, difference, hit, hits[y * columns + x - 1]);
                    if (y > 0)
                        IncludeHeight(maximum, difference, hit, hits[(y - 1) * columns + x - 1]);
                }
                if (x < columns - 1)
                {
                    IncludeHeight(maximum, difference, hit, hits[y * columns + x + 1]);
                    if (y < rows - 1)
                        IncludeHeight(maximum, difference, hit, hits[(y + 1) * columns + x + 1]);
                }

                vertex[0] = hit.x;
                vertex[1] = hit.y;
                bool invalid = hit.z == s_infinity;
                float height = invalid ? particle->position.m128_f32[2] : hit.z;
                vertex[2] = height;
                if (maximum > threshold || invalid)
                    vertex[6] = 0.0f;
                else
                    vertex[6] = 1.0f;
                Vector3f position(hit.x, hit.y, height);
                boundsMin.v = _mm_max_ps(boundsMin.v, position.simd);
                boundsMax.v = _mm_min_ps(boundsMax.v, position.simd);
                vertex += 8;
            }
        }

        Math::AABB &box = collision;
        box.max.v = boundsMin.v;
        box.min.v = boundsMax.v;
        b4ec = true;
        Array<Splat> &splats = splatObject->arr;
        splats.SetSize(splats.size + 1);
        Splat &splat = splats[splats.size - 1];
        reinterpret_cast<__m128 &>(splat) = particle->position;
        splat.poolSlot = slot;
        splat.inverseLife = (float)(1.0 / blueprint->splat.lifetime);
        splat.age = 0.0f;
        if (blueprint->splat.flip.flag3)
            splat.flipbookPosition = (float)(Random15() * 3.0518509447574615e-05);
        else
            splat.flipbookPosition = 0.0f;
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
            delta = blueprint->splat.flip.framesPerSecond * dt / frames;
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
        UserParamMap::ConstCursor copy = m->Find(key);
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

extern __declspec(selectany) void (
    ECBase::ECDynArray<GraphicsStructures::SpeedTreeForest::ModelGroup *>::*const g_emit_ModelGroupPtr_DeleteAll)(
    bool) = &ECBase::ECDynArray<GraphicsStructures::SpeedTreeForest::ModelGroup *>::DeleteAll;

// FUNCTION: 0x00541A10 ECBase::ECDynArray<GraphicsStructures::EmitterAttachmentShape>::ECDynArray
namespace ECBase
{
template <> __forceinline void ECDynArrayResizeDefault(std::vector<AttachmentShape> &v, unsigned int n)
{
    v.resize(n);
}
} // namespace ECBase

// Raw pointer elements stored as unsigned int (Eclipse::IGraphicsInternal::FlushDeferredDeletes, 0x00843090).
template <> inline __declspec(noinline) void ECBase::ECDynArray<unsigned int>::DeleteAll(bool release)
{
    const size_t count = this->InlineSize();
    for (size_t i = 0; i < count; ++i)
    {
        ::operator delete((void *)this->CheckedAt(i));
    }
    if (release)
    {
        this->clear();
        std::vector<unsigned int>().swap(*this);
    }
    else
    {
        this->resize(0, 0);
    }
}

extern __declspec(selectany) void (ECBase::ECDynArray<unsigned int>::*const g_emit_UInt_DeleteAll)(bool) =
    &ECBase::ECDynArray<unsigned int>::DeleteAll;

// FUNCTION: 0x00541AE0
GraphicsStructures::EmitterSplatParameters::EmitterSplatParameters() : colourMultiplier(0.0f, 0.0f, 0.0f, 0.0f)
{
    width = 0.0f;
    gridColumns = 0;
    height = 0.0f;
    gridRows = 0;
    rotationRange = 0.0f;
    lifetime = 0.0f;
    colourMultiplier = Math::PointUA4f::GetOne();
}

// From src/Rendering/0x00541BD0_GraphicsStructures_SplatObject_SplatObject.cpp
// FUNCTION: 0x00541BD0
GraphicsStructures::SplatObject::SplatObject(int unused, unsigned int w, unsigned int h, unsigned int d, void *vec4)
    : arr(0)
{
    const int *v = (const int *)vec4;
    colourMultiplier[0] = v[0];
    colourMultiplier[1] = v[1];
    colourMultiplier[2] = v[2];
    colourMultiplier[3] = v[3];
    Graphics::MaterialObjectManager *mgr = Graphics::MaterialObjectManager::Get();
    materialInstance = mgr->CreateInstance((void *)unused);
    vertexPool =
        new SplatObjectVertexPool((volatile unsigned int &)w, (volatile unsigned int &)h, (volatile unsigned int &)d);
    Renderer::VertexStream stride;
    stride.index = vertexPool->vertexBuffer;
    stride.offset = 0;
    stride.baseVertex = 0;
    stride.stride = 32;
    std::vector<Renderer::VertexStream> verts(0);
    verts.push_back(stride);
    VertexElement elems[4];
    elems[0].stream = 0;
    elems[0].type = 2;
    elems[0].usage = 0;
    elems[0].usageIndex = 0;
    elems[0].method = 0;
    elems[1].stream = 0;
    elems[1].type = 3;
    elems[1].usage = 5;
    elems[1].usageIndex = 0;
    elems[1].method = 0;
    elems[1].offset = D3DDriver::GetVertexElementTypeSize(2);
    elems[2].stream = 0;
    elems[2].type = 4;
    elems[2].usage = 10;
    elems[2].usageIndex = 0;
    elems[2].method = 0;
    elems[2].offset = elems[1].offset + D3DDriver::GetVertexElementTypeSize(elems[1].type);
    elems[3].stream = -1;
    Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    void *indices = reinterpret_cast<void *>(vertexPool->indexBuffer);
    drawBatch =
        driver->CreateIndexedBatch(indices, &verts, (w - 1) * (h - 1) * d * 6, 0, 0, 0, 0, elems, w * h * d, 0, 1);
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
                shapes[bindingIndex].spawnAccumulator = 0.0f;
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
    inheritPosition.v = Vector3f::Zero().simd;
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
    switch (params.alignmentMode)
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

float GraphicsStructures::ObjectNodeEmitter::s_infinity = std::numeric_limits<float>::infinity();

// folded with 0x005B0F00
void *GraphicsStructures::ObjectNodeEmitter::GetName()
{
    return ObjectNode::GetName();
}

Graphics::IRenderableNode *GraphicsStructures::ObjectNodeEmitter::vf2C()
{
    return this;
}
