// The original translation unit of the emitter code 0x0053DEF0..0x00542610, functions in exe order. Every user of
// the file-static g_randomState is here (dev/translation-units.md, "File statics").

#include "PCH/GraphicsPCH.h"
#include "Graphics/MemoryFootprintTally.h"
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
#include "ECBase/ECStringHashParams.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECString.h"
#include "Math/Float4.h"
#include "Math/VectorUA4f.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/Dependency.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Physics/PhysicsActor.h"
#include "GraphicsStructures/SpriteParticle.h"
#include "Physics/IPhysicsScene.h"
#include "Graphics/ISceneInstance.h"
#include "Math/CollisionOutputParameter.h"
#include "Math/Vector3.h"
#include "Math/Vector3f.h"
#include <math.h>
#include "GraphicsStructures/ObjectNodePointLight.h"
#include "Math/Math.h"
class NxShape;
#include "GraphicsStructures/EmitterParameters.h"
#include "Quaternion.h"
#include "dao_vc8_intrin.h"
#include "GraphicsStructures/Array.h"
namespace GraphicsStructures
{
// Called out of line here; the bodies live in the units that emit them.
template <> Array<Vector3>::~Array() throw();
template <> void Array<Vector3f>::SetCapacity(unsigned int n);
template <> void Array<Vector3f>::SetSize(unsigned int n);
template <> Vector3f &Array<Vector3f>::operator[](unsigned int index);
} // namespace GraphicsStructures
#include "GraphicsStructures/SpawnVolumeMesh.h"
#include "Math/Vector4f.h"
#include "GraphicsStructures/SpawnVolume.h"
#include <vector>
#include "GraphicsStructures/TriangleIndices16.h"
#include "Graphics/GraphicsDriver.h"
#include "ECBase/ECDynArray.h"
#include "Animation/ModelAnimation.h"
#include <string>
#include <string.h>
#include "Graphics/MaterialObjectManager.h"
#include <new>
#include <stdlib.h>
#include "GraphicsStructures/EmitterSplatParameters.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Math/PointUA4f.h"
#include "ECBase/ECDynArrayOps.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include "Renderer/VertexStreamList.h"
#include "GraphicsStructures/Splat.h"
#include "GraphicsStructures/SpawnVolumeSphere.h"
#include "GraphicsStructures/SpawnVolumeCylinder.h"
#include "GraphicsStructures/SpawnVolumeBox.h"

// FUNCTION: 0x00ACF710 `dynamic initializer for 'GraphicsStructures::ObjectNodeEmitter::s_infinity''
float GraphicsStructures::ObjectNodeEmitter::s_infinity = std::numeric_limits<float>::infinity();

// Original ECDynArray<T>::s_default = T() value-initializes POD structs dynamically (0x00ACE770);
// selectany matches SpawnVolumeMesh.cpp's COMDAT and emits the trailing .CRT$XCU zero slot (0x00ADB0B0).
template <>
__declspec(selectany) GraphicsStructures::TriangleIndices16
    ECBase::ECDynArray<GraphicsStructures::TriangleIndices16>::s_default = GraphicsStructures::TriangleIndices16();

namespace GraphicsStructures
{
// FUNCTION: 0x0053DD10 GraphicsStructures::Array<GraphicsStructures::Splat>::operator[]
// FUNCTION: 0x0053DD20 GraphicsStructures::Array<Vector3>::operator[]

} // namespace GraphicsStructures

namespace Physics
{
unsigned char __cdecl GetShapeAllowEmitterSpawn(NxShape *shape);

float __cdecl GetShapeVolume(NxShape *shape);

} // namespace Physics

namespace Math
{

}

float __cdecl RandomUnitFloat();

float __cdecl RandomSignedUnitFloat();

static unsigned int g_randomState;

extern Eclipse::IGraphicsInternal *g_graphics;

namespace GraphicsStructures
{
inline bool IsExpired(const Splat &splat)
{
    if (splat.age < 0.0f)
        return true;
    return splat.inverseLife * splat.age >= 1.0;
}

} // namespace GraphicsStructures

namespace Math
{

}

extern const double g_randomScale15;

extern const float DAT_00AFA650;

namespace GraphicsStructures
{
extern unsigned int ParticleRandomSeedSpread;

}

namespace D3DDriver
{
unsigned int VertexElementSizeOf(int);

}

typedef GraphicsStructures::EmitterAttachmentShape AttachmentShape;

// FUNCTION: 0x0053DEF0
inline float RandomUnitFloat(void)
{
    g_randomState = g_randomState * 0x343fd + 0x269ec3;
    return (float)(int)((g_randomState >> 0x10) & 0x7fff) * 3.0518509447574615e-05;
}

// FUNCTION: 0x0053DF30
float __cdecl RandomSignedUnitFloat(void)
{
    g_randomState = g_randomState * 0x343fd + 0x269ec3;
    return (float)(int)((g_randomState >> 0x10) & 0x7fff) * 6.103701889514923e-05 - 1.0;
}

// FUNCTION: 0x0053DF70
unsigned int RandomBelow(unsigned int param_1)
{
    g_randomState = g_randomState * 0x343fd + 0x269ec3;
    return ((g_randomState >> 0x10) & 0x7fff) % param_1;
}

// FUNCTION: 0x0053DFA0
Vector3 *Vector3::RotateAboutAxis(Vector3 *__restrict out, const Vector3 *v, const Vector3 *axis, float angle)
{
    float c;
    float s;
    DAO_SinCos(angle, &s, &c);
    float t = 1.0f - c;
    double xyt = (double)(axis->y * (t * axis->x));
    double zs = (double)(axis->z * s);
    double x = axis->x;
    double xzt = (double)(axis->z * (t * axis->x));
    double ys = (double)(axis->y * s);
    Vector3 r;
    r.x = ((x * x - 1.0f) * t + 1.0f) * v->x + (xyt - zs) * v->y + (ys + xzt) * v->z;
    r.y = (xyt + zs) * v->x + ((axis->y * axis->y - 1.0f) * t + 1.0f) * v->y +
          (axis->y * t * axis->z - axis->x * s) * v->z;
    double zy = (axis->y * t * axis->z + axis->x * s) * v->y;
    r.z = zy + (xzt - ys) * v->x + ((axis->z * axis->z - 1.0f) * t + 1.0f) * v->z;
    *out = r;
    return out;
}

// FUNCTION: 0x0053E280
GraphicsStructures::EmitterParameters::EmitterParameters()
{
    spawnSpreadX = 0.0f;
    spawnSpreadY = 0.0f;
    movementSpreadX = 0.0f;
    movementSpreadY = 0.0f;
    v50.x = 0.0f;
    v50.y = 0.0f;
    v50.z = 0.0f;
    ageMapColorMultiplier[0] = 0.0f;
    ageMapColorMultiplier[1] = 0.0f;
    ageMapColorMultiplier[2] = 0.0f;
    ageMapColorMultiplier[3] = 0.0f;
    worldAxisAcceleration.x = 0.0f;
    worldAxisAcceleration.y = 0.0f;
    worldAxisAcceleration.z = 0.0f;
    worldAccelerationX = 0.0f;
    worldAccelerationY = 0.0f;
    worldAccelerationZ = 0.0f;
    vC0.x = 0.0f;
    vC0.y = 0.0f;
    vC0.z = 0.0f;
    vD0.x = 0.0f;
    vD0.y = 0.0f;
    vD0.z = 0.0f;
    memset((void *)this, 0, 0xe0);
    targetRadius = -1.0f;
}

namespace GraphicsStructures
{
// FUNCTION: 0x0053E310
Splat::Splat()
{
    flipbookPosition = scaleY = scaleX = inverseLife = age = 0.0f;
}

} // namespace GraphicsStructures

// FUNCTION: 0x0053E340
int GraphicsStructures::EmitterUpdateTask::Execute(float unused)
{
    emitter->Update(false, -1.0f);
    return 3;
}

#define NEG(out, vv) (*(Vector3f *)(out) = -*(const Vector3f *)(vv))
#define CPY(out, vv) (*(Vector3f *)(out) = *(const Vector3f *)(vv))

static inline void Cross(Math::Vector4f &result, float leftZ, float leftY, float leftX, const Vector3 &right)
{
    result.x = leftY * right.z - leftZ * right.y;
    result.y = leftZ * right.x - leftX * right.z;
    result.z = leftX * right.y - leftY * right.x;
}

static inline unsigned NextRandom(unsigned state)
{
    state = state * 0x343fd + 0x269ec3;
    g_randomState = state;
    return (state >> 16) & 0x7fff;
}

// FUNCTION: 0x0053E380
void GraphicsStructures::SpawnVolumeSphere::Sample(Vector3 *position, Vector3 *normal, bool within, bool invertNormals,
                                                   bool normalsAsDirection)
{
    float *outPosition = &position->x;
    float *outNormal = &normal->x;
    float r = this->radius;
    if (within)
        r *= RandomUnitFloat();
    float yaw = (float)(RandomUnitFloat() * 360.0);
    float pitch = (float)(RandomUnitFloat() * 180.0);
    Math::Vector4f rv, n;
    Vector3 *p = Vector3::Normalized(reinterpret_cast<Vector3 *>(&n),
                                     Quaternion::RotateVector(reinterpret_cast<Vector3 *>(&rv),
                                                              &Quaternion::FromYawPitchRoll(yaw, pitch, 0.0f),
                                                              reinterpret_cast<const Vector3 *>(&Vector3f::UnitZ())));
    ((Vector3f *)outNormal)->simd = *reinterpret_cast<const __m128 *>(p);
    Math::Vector4f pos;
    pos.x = r * outNormal[0];
    pos.y = outNormal[1] * r;
    pos.z = r * outNormal[2];
    ((Vector3f *)outPosition)->simd = pos.v;
    if (normalsAsDirection)
    {
        if (invertNormals)
        {
            Math::Vector4f neg;
            neg.x = -outNormal[0];
            neg.y = -outNormal[1];
            neg.z = -outNormal[2];
            ((Vector3f *)outNormal)->simd = neg.v;
        }
    }
    else
    {
        ((Vector3f *)outNormal)->simd = Vector3f::UnitZ().simd;
    }
}

// FUNCTION: 0x0053E540
void GraphicsStructures::SpawnVolumeCylinder::Sample(Vector3 *outPosition, Vector3 *outNormal, bool within,
                                                     bool invertNormals, bool normalsAsDirection)
{
    unsigned state = g_randomState * 0x343fd + 0x269ec3;
    float radialDistance = this->radius;
    float signedFraction = (float)((double)(float)(int)(state >> 16 & 0x7fff) * 6.103701889514923e-05 - 1.0);
    float axialDistance = signedFraction * this->height * 0.5;
    if (within)
    {
        state = state * 0x343fd + 0x269ec3;
        float fraction = (float)((double)(int)(state >> 16 & 0x7fff) * 3.0518509447574615e-05);
        radialDistance *= fraction;
    }
    g_randomState = state * 0x343fd + 0x269ec3;
    float angleFraction = (float)(int)(g_randomState >> 16 & 0x7fff) * 3.0518509447574615e-05;
    float angle = (float)((angleFraction + angleFraction) * 3.1415927410125732);
    const Vector3f &unitZ = Vector3f::UnitZ();
    const Vector3 &cylinderAxis = this->axis;
    Math::Vector4f tangent;
    {
        Math::Vector4f cross;
        Cross(cross, unitZ.z, unitZ.y, unitZ.x, cylinderAxis);
        Vector3::Normalized(&tangent, &cross);
    }
    Math::Vector4f rotatedTangent;
    Math::Vector4f *direction;
    {
        Quaternion rotation;
        rotation.FromAxisAngle(&cylinderAxis.x, angle);
        direction = Quaternion::RotateVector(&rotatedTangent, &rotation, reinterpret_cast<const Vector3 *>(&tangent));
    }

    Math::Vector4f unitDirection;
    *(__m128 *)outNormal = Vector3::Normalized(&unitDirection, direction)->v;

    Math::Vector4f radial, axial;
    radial.x = radialDistance * outNormal->x;
    radial.y = radialDistance * outNormal->y;
    radial.z = radialDistance * outNormal->z;

    const float *axisData = &this->axis.x;
    axial.x = axialDistance * axisData[0];
    axial.y = axialDistance * axisData[1];
    axial.z = axialDistance * axisData[2];
    *(__m128 *)outPosition = _mm_add_ps(axial.v, radial.v);

    if (normalsAsDirection)
    {
        if (invertNormals)
        {
            Math::Vector4f neg;
            neg.x = -outNormal->x;
            neg.y = -outNormal->y;
            neg.z = -outNormal->z;
            *(__m128 *)outNormal = neg.v;
        }
    }
    else
    {
        *(__m128 *)outNormal = Vector3f::UnitZ().simd;
    }
}

// FUNCTION: 0x0053E790
void GraphicsStructures::SpawnVolumeBox::Sample(Vector3 *outPosition, Vector3 *outNormal, bool within,
                                                bool invertNormals, bool normalsAsDirection)
{
    unsigned s1 = g_randomState * 0x343fd + 0x269ec3;
    float rx = (float)(int)(s1 >> 16 & 0x7fff) * 3.0518509447574615e-05f;
    outPosition->x = (maxX - minX) * rx + minX;
    unsigned s2 = s1 * 0x343fd + 0x269ec3;
    float ry = (float)(int)(s2 >> 16 & 0x7fff) * 3.0518509447574615e-05f;
    outPosition->y = (maxY - minY) * ry + minY;
    unsigned s3 = s2 * 0x343fd + 0x269ec3;
    float rz = (float)(int)(s3 >> 16 & 0x7fff) * 3.0518509447574615e-05f;
    outPosition->z = (maxZ - minZ) * rz + minZ;
    unsigned s4 = s3 * 0x343fd + 0x269ec3;
    unsigned r = s4 >> 16 & 0x7fff;
    if (within != 1)
    {
        switch (r % 6)
        {
        case 0:
            outPosition->x = minX;
            NEG(outNormal, ((Vector3 *)&Vector3f::UnitX()));
            break;
        case 1:
            outPosition->x = maxX;
            CPY(outNormal, ((Vector3 *)&Vector3f::UnitX()));
            break;
        case 2:
            outPosition->y = minY;
            NEG(outNormal, Vector3::UnitY());
            break;
        case 3:
            outPosition->y = maxY;
            CPY(outNormal, Vector3::UnitY());
            break;
        case 4:
            outPosition->z = minZ;
            NEG(outNormal, (Vector3 *)&Vector3f::UnitZ());
            break;
        default:
            outPosition->z = maxZ;
            CPY(outNormal, (Vector3 *)&Vector3f::UnitZ());
            break;
        }
    }
    unsigned r2 = NextRandom(s4);
    if (normalsAsDirection)
    {
        if (within == 1)
        {
            switch (r2 % 3)
            {
            case 0:
                if (outPosition->x - minX < maxX - outPosition->x)
                    NEG(outNormal, ((Vector3 *)&Vector3f::UnitX()));
                else
                    CPY(outNormal, ((Vector3 *)&Vector3f::UnitX()));
                break;
            case 1:
                if (outPosition->y - minY < maxY - outPosition->y)
                    NEG(outNormal, Vector3::UnitY());
                else
                    CPY(outNormal, Vector3::UnitY());
                break;
            default:
                if (outPosition->z - minZ < maxZ - outPosition->z)
                    NEG(outNormal, (Vector3 *)&Vector3f::UnitZ());
                else
                    CPY(outNormal, (Vector3 *)&Vector3f::UnitZ());
                break;
            }
            if (invertNormals)
                NEG(outNormal, (Vector3 *)outNormal);
        }
    }
    else
    {
        CPY(outNormal, (Vector3 *)&Vector3f::UnitZ());
    }
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
bool GraphicsStructures::SpawnVolume::vf04()
{
    return false;
}

// Preserve the executable's out-of-line library calls.
// FUNCTION: 0x0053EB80
void GraphicsStructures::ObjectNodeEmitter::CollectResourceFootprint(Graphics::MemoryFootprintTally *context)
{
    unsigned int saved = context->flags;
    context->flags = 4;
    ObjectNode::CollectResourceFootprint(context);
    if (emitterBlueprint)
    {
        emitterBlueprint->CollectResourceFootprint(context);
    }
    context->flags = saved;
}

// FUNCTION: 0x0053EBC0
void GraphicsStructures::ObjectNodeEmitter::BuildUpdateContext(EmitterUpdateContext *ctx, const float *v0,
                                                               const float *v1, const float *v2, const float *v3)
{
    ctx->vectors[1].v = *(const __m128 *)v1;
    ctx->vectors[3].v = *(const __m128 *)v3;
    ctx->vectors[2].v = *(const __m128 *)v2;
    ctx->vectors[0].v = *(const __m128 *)v0;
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
    if (0.0 > dt)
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
    else if (emitType == 1 && burstArmed)
    {
        count = DAO_FloatToInt(RandomSignedUnitFloat() * params.birthrateRange + params.birthrate);
        burstArmed = false;
    }
    return count;
}

// FUNCTION: 0x0053EE60
void GraphicsStructures::ObjectNodeEmitter::SubmitSplats(Renderer::RenderContext *drawContext)
{
    SplatObject *splats = splatObject;
    if (splats != 0 && splats->arr.size != 0)
    {
        // +0 is the MaterialObjectManager::CreateInstance result
        // (SplatObject::SplatObject 0x00541C49)
        splats->materialInstance->Render(splats->drawBatch, drawContext, 1);
    }
}

// FUNCTION: 0x0053EE90
void GraphicsStructures::ObjectNodeEmitter::GetUserParamName(ECBase::ECString *out)
{
    *out = emitterBlueprint->wsD;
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
    __m128 *p3C0 = &this->params.worldAxisAcceleration.v;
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
    __m128 *p3F0 = &this->params.vC0.v;
    *p3F0 = bp->defaultTangent.simd;
    bp = this->emitterBlueprint;
    this->params.vD0.v = bp->defaultNormal.simd;
}

// FUNCTION: 0x0053F070
void GraphicsStructures::ObjectNodeEmitter::UpdateDistanceFade(float dt)
{
    if (distanceFadeDirection > 0.0f)
    {
        SetRenderFlag(0x400, false);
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
            distanceFade = 0.0f;
            SetRenderFlag(0x400u, true);
        }
    }
}

// FUNCTION: 0x0053F220 GraphicsStructures::Array<Vector3>::Array

// FUNCTION: 0x0053F250 GraphicsStructures::Array<Vector3>::SetSize

// Preserve the out-of-line axis vector accessors used by InitOrientation.

static inline Vector3f ScaleSpawnVector(const Vector3f *v, const float &s)
{
    Vector3f r;
    r.x = s * v->x;
    r.y = v->y * s;
    r.z = s * v->z;
    return r;
}

static inline unsigned Rand15Spawn(unsigned &s)
{
    s = s * 0x343fd + 0x269ec3;
    return (s >> 16) & 0x7fff;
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

// FUNCTION: 0x0053F440
void GraphicsStructures::SpawnVolumeMesh::Sample(Vector3 *position, Vector3 *normal, bool within, bool invertNormals,
                                                 bool normalsAsDirection)
{
    Vector3f *outPosition = (Vector3f *)position;
    Vector3f *outNormal = (Vector3f *)normal;
    if (!(within && verts.size > 0))
    {
        if (tris.RawFirst() == 0 || tris.RawLast() - tris.RawFirst() == 0)
        {
            *outPosition = Vector3f();
            *outNormal = Vector3f::UnitZ();
            return;
        }
        float w1 = 0.0f, w2 = 0.0f, w3 = 0.0f;
        Vector3f sc, sb, sa;
        unsigned count = tris.size();
        unsigned idx = NextRandom(g_randomState) % count;
        unsigned ia = tris[idx].i0;
        unsigned ib = tris[idx].i1;
        unsigned ic = tris[idx].i2;
        Vector3f *a = &verts[ia];
        Vector3f *b = &verts[ib];
        Vector3f *c = &verts[ic];
        unsigned st = g_randomState;
        w1 = (float)(int)Rand15Spawn(st) * 3.0518509447574615e-05;
        unsigned r2 = Rand15Spawn(st);
        w2 = (float)(int)r2 * 3.0518509447574615e-05;
        st = st * 0x343fd + 0x269ec3;
        g_randomState = st;
        w3 = (float)(int)((st >> 16) & 0x7fff) * 3.0518509447574615e-05;
        float inv = 1.0f / (w1 + w2 + w3);
        w1 = inv * w1;
        w2 = inv * w2;
        w3 = w3 * inv;
        sc = ScaleSpawnVector(c, w3);
        sb = ScaleSpawnVector(b, w2);
        sa = ScaleSpawnVector(a, w1);
        *outPosition = sb + sa + sc;
        if (normalsAsDirection)
        {
            Vector3f *na = &normals[ia];
            Vector3f *nb = &normals[ib];
            Vector3f *nc = &normals[ic];
            sc = ScaleSpawnVector(nc, w3);
            sb = ScaleSpawnVector(nb, w2);
            sa = ScaleSpawnVector(na, w1);
            *outNormal = sb + sa + sc;
            if (invertNormals)
                *outNormal = -*outNormal;
        }
        else
            *outNormal = Vector3f::UnitZ();
    }
    else
    {
        unsigned cnt = verts.size;
        unsigned st = g_randomState;
        float k = 0.0f;
        Vector3f *a, *b = 0;
        Vector3f sb, sa;
        a = &verts[Rand15Spawn(st) % (cnt - 1)];
        b = &verts[Rand15Spawn(st) % (cnt - 1)];
        st = st * 0x343fd + 0x269ec3;
        g_randomState = st;
        k = (float)(int)((st >> 16) & 0x7fff) * 3.0518509447574615e-05;
        float ik = 1.0f - k;
        sb = ScaleSpawnVector(b, ik);
        sa = ScaleSpawnVector(a, k);
        *outPosition = sb + sa;
        if (normalsAsDirection)
        {
            Math::Vector4f d(_mm_sub_ps(b->simd, a->simd));
            Math::Vector4f t;
            *outNormal = Vector3f(Vector3::Normalized(&t, &d)->v);
            if (invertNormals)
                *outNormal = -*outNormal;
        }
        else
            *outNormal = Vector3f::UnitZ();
    }
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
bool GraphicsStructures::SpawnVolumeMesh::vf04()
{
    return true;
}

// FUNCTION: 0x0053F980
void GraphicsStructures::ObjectNodeEmitter::Birth(__m128 *outPositionAndVelocity, const float *position,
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
        float *rv = &Quaternion::RotateVector((Vector3 *)&work.mat, (&this->worldRotation), (const Vector3 *)&vel)->x;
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
        float *r = &Vector3::Normalized(&work.mat, &scratch)->x;
        vel.v = *(__m128 *)r;
    }
    if (this->params.spawnSpreadX != 0.0)
    {
        g_randomState = g_randomState * 0x343fd + 0x269ec3;
        int r = (g_randomState >> 0x10) & 0x7fff;
        Vector3 *axis = ((Vector3 *)&Vector3f::UnitX());
        float scale = (float)((double)r * 6.103701889514923e-05 - 1.0) * this->params.spawnSpreadX;
        float *rr = &Vector3::RotateAboutAxis(
                         (Vector3 *)&scratch, (const Vector3 *)&vel,
                         Quaternion::RotateVector((Vector3 *)&work.mat, (&this->worldRotation), axis), scale)
                         ->x;
        vel.v = *(__m128 *)rr;
    }
    if (this->params.spawnSpreadY != 0.0)
    {
        g_randomState = g_randomState * 0x343fd + 0x269ec3;
        int r = (g_randomState >> 0x10) & 0x7fff;
        Vector3 *axis = Vector3::UnitY();
        float scale = (float)((double)r * 6.103701889514923e-05 - 1.0) * this->params.spawnSpreadY;
        float *rr = &Vector3::RotateAboutAxis(
                         (Vector3 *)&scratch, (const Vector3 *)&vel,
                         Quaternion::RotateVector((Vector3 *)&work.mat, (&this->worldRotation), axis), scale)
                         ->x;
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
        float *dv = &Vector3::DivideScalar(&work.mat, &scratch, dt)->x;
        __m128 result = _mm_add_ps(*(__m128 *)dv, vel.v);
        _mm_store_ps(outPositionAndVelocity[0].m128_f32, pos.v);
        _mm_store_ps(outPositionAndVelocity[1].m128_f32, result);
    }
    else
    {
        outPositionAndVelocity[0] = pos.v;
        outPositionAndVelocity[1] = vel.v;
    }
}

// FUNCTION: 0x0053FD60 GraphicsStructures::Array<GraphicsStructures::Splat>::~Array

// FUNCTION: 0x0053FF80
GraphicsStructures::AgeMapKey::AgeMapKey() : color(0.0f, 0.0f, 0.0f, 0.0f)
{
    percentLifeElapsed = 0.0f;
    inverseGapFromPrevious = 0.0f;
    color = Math::PointUA4f::GetOrigin();
    scaleX = 1.0f;
    scaleY = 1.0f;
}

// FUNCTION: 0x00540010
GraphicsStructures::SplatObject::~SplatObject()
{
    Graphics::GetSubmitDriver()->DestroyBatch(drawBatch);
    if (materialInstance)
        delete materialInstance;
    if (vertexPool)
        delete vertexPool;
}

static inline float SplatPercentLifeElapsed(const GraphicsStructures::Splat &particle)
{
    double fraction;
    if (particle.inverseLife == -1.0f)
        return 0.0f;
    if (particle.age < 0.0f)
        goto expired;

    float elapsed = particle.age;
    fraction = elapsed * particle.inverseLife;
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
                                         object->colourMultiplier, 1.0f, 1.0f, 1.0f);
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

// FUNCTION: 0x00540450 GraphicsStructures::Array<GraphicsStructures::Splat>::Array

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

namespace
{
inline int Random15()
{
    g_randomState = g_randomState * 0x343fd + 0x269ec3;
    return (g_randomState >> 16) & 0x7fff;
}

inline Vector3f Add(const Vector3f &a, const Vector3f &b)
{
    return Vector3f(_mm_add_ps(a.simd, b.simd));
}

inline Vector3f Negated(const Vector3f &a)
{
    float x = -a.x;
    float y = -a.y;
    float z = -a.z;
    return Vector3f(x, y, z);
}

inline Vector3f Scaled(const Vector3f &axis, float factor)
{
    return Vector3f(axis.x * factor, axis.y * factor, axis.z * factor);
}

// The ray end points are unnamed temporaries (they share stack slots with
// columnOrigin and the scaled column step, as in the original frame). The
// store keeps z, and with it y, in a float temporary until x has been
// written, which is the order the original stores them in.
inline Vector3f RayPoint(const Vector3f &p, double dz)
{
    float y = p.y;
    float z;
    // HACK(0x005405E0): store restores the original y/z float staging (see the comment above)
    const_cast<volatile float &>(z) = (float)(p.z + dz);
    return Vector3f(p.x, y, z);
}

inline Vector3 &CopyVector3(Vector3 &dst, const Vector3 &src)
{
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
    return dst;
}

inline void IncludeHeight(float &maximum, float &difference, const Vector3 &center, const Vector3 &neighbor)
{
    difference = fabs(neighbor.z - center.z);
    if (!(maximum > difference))
        maximum = difference;
}

} // namespace

// FUNCTION: 0x005405E0
void GraphicsStructures::ObjectNodeEmitter::SpawnSplat(SpriteParticle *particle)
{
    ObjectNodeEmitterBlueprint *blueprint = emitterBlueprint;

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
    Physics::IPhysicsScene *scene = owner->GetScene()->GetPhysicsScene(0);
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
        boundsComputed = true;
        Array<Splat> &splats = splatObject->arr;
        splats.SetSize(splats.size + 1);
        Splat &splat = splats[splats.size - 1];
        splat.position.simd = particle->position;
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
                if (holdLastFrame && float(splat->flipbookPosition + delta) >= 1.0f)
                    splat->flipbookPosition = lastFrame;
                else
                    splat->flipbookPosition = splat->flipbookPosition + delta;
            }
            ++i;
        }
    }
}

// FUNCTION: 0x005413E0
void GraphicsStructures::ObjectNodeEmitter::SetUserParameters(UserParamMap *m)
{
    ECBase::ECString key;
    ECBase::ECString *src = &emitterBlueprint->wsD;
    key = *src;
    if (key.length() > 0)
    {
        UserParamMap::ConstCursor copy = m->FindCursor(key);
        if (copy.second)
        {
            Graphics::MaterialObjectInstance *instance = materialInstance;
            if (!instance)
                return;
            materialInstance->SetParameter(L"mml_vUserColorMultiplier", m->GetValue(copy), false);
        }
    }
}

// FUNCTION: 0x005414E0
GraphicsStructures::ObjectNodeEmitter::~ObjectNodeEmitter()
{
    if (updateTask)
        delete updateTask;
    if (splatObject)
        delete splatObject;
}

// FUNCTION: 0x00541610
inline Graphics::IBaseObject *GraphicsStructures::ObjectNodeEmitter::GetOwnerObject()
{
    return owner;
}

namespace ECBase
{
// FUNCTION: 0x00541980 ECBase::ECDynArray<GraphicsStructures::Dependency *>::operator=
// FUNCTION: 0x005419A0 ECBase::ECDynArray<GraphicsStructures::AgeMapKey>::ECDynArray<GraphicsStructures::AgeMapKey>
// FUNCTION: 0x00541A10 ECBase::ECDynArray<GraphicsStructures::EmitterAttachmentShape>::ECDynArray

template <> inline void ECDynArrayResizeDefault(std::vector<AttachmentShape> &v, unsigned int n)
{
    v.resize(n);
}
} // namespace ECBase

// FUNCTION: 0x00541AA0 ECBase::ECDynArray<GraphicsStructures::EmitterAttachmentShape>::ResizeZeroFilled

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
GraphicsStructures::SplatObject::SplatObject(const ECBase::ECString *unused, unsigned int w, unsigned int h,
                                             unsigned int d, const Math::PointUA4f *colourMul)
    : arr(0), colourMultiplier(*colourMul)
{
    Graphics::MaterialObjectManager *mgr = Graphics::MaterialObjectManager::Get();
    materialInstance = mgr->CreateInstance(unused);
    vertexPool = new SplatObjectVertexPool(w, h, d);
    Renderer::VertexStreamEntry stride;
    stride.stream = vertexPool->vertexBuffer;
    stride.number = 0;
    stride.byteOffset = 0;
    stride.stride = 32;
    ECBase::ECDynArray<Renderer::VertexStreamEntry> verts(0);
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
    elems[1].offset = D3DDriver::VertexElementSizeOf(2);
    elems[2].stream = 0;
    elems[2].type = 4;
    elems[2].usage = 10;
    elems[2].usageIndex = 0;
    elems[2].method = 0;
    elems[2].offset = elems[1].offset + D3DDriver::VertexElementSizeOf(elems[1].type);
    elems[3].stream = -1;
    Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    Graphics::IndexRenderStream *indices = vertexPool->indexBuffer;
    drawBatch =
        driver->CreateIndexedBatch(indices, &verts, (w - 1) * (h - 1) * d * 6, 0, 0, 0, 0, elems, w * h * d, 0, 1);
}

// FUNCTION: 0x00541E00
GraphicsStructures::ObjectNodeEmitter::ObjectNodeEmitter(Object *owner, ObjectNodeBlueprint *blueprint)
    : ObjectNode(owner, blueprint), boundsMin(0.0f, 0.0f, 0.0f), boundsMax(0.0f, 0.0f, 0.0f), emitterBlueprint(0),
      burstArmed(false), emitType(0), targetNode(0), previousWorldPosition(0.0f, 0.0f, 0.0f),
      worldPosition(0.0f, 0.0f, 0.0f), inheritPosition(0.0f, 0.0f, 0.0f), previousInheritPosition(0.0f, 0.0f, 0.0f),
      worldRotation(0.0f, 0.0f, 0.0f, 1.0f), inheritRotation(0.0f, 0.0f, 0.0f, 1.0f),
      previousInheritRotationConjugate(0.0f, 0.0f, 0.0f, 1.0f), attachmentBound(false), shapes(0),
      attachmentTotalVolume(0), splatObject(0), clearRequested(false), opacity(1), emitterManager(0), index(0),
      distanceFade(1), distanceFadeDirection(0)
{
    Math::Vector4f *__restrict lower = &boundsMin;
    Math::Vector4f *upper = &boundsMax;
    {
        Vector3f t(Vector3(-s_infinity, -s_infinity, -s_infinity));
        lower->v = t.simd;
    }
    {
        Vector3f t(Vector3(s_infinity, s_infinity, s_infinity));
        upper->v = t.simd;
    }
    boundsComputed = false;
    updateTask = new EmitterUpdateTask(this);
}

// FUNCTION: 0x005420F0
bool GraphicsStructures::ObjectNodeEmitter::BindToPhysicsShapes(Physics::PhysicsActor *actor, bool spawnOnSurface,
                                                                bool useNormalForVelocity)
{
    Physics::PhysicsActor *physActor = actor;
    bool bound = false;
    if (physActor != 0)
    {
        unsigned int count = physActor->shapes.size();
        for (unsigned int i = 0; i < count; ++i)
        {
            NxShape *shape = physActor->shapes[i].ptr;
            if (shape != 0 && Physics::GetShapeAllowEmitterSpawn(shape))
            {
                unsigned int bindingIndex = shapes.size();
                shapes.ResizeZeroFilled(bindingIndex + 1);
                shapes[bindingIndex].actor = actor;
                shapes[bindingIndex].spawnAccumulator = 0.0f;
                shapes[bindingIndex].spawnOnSurface = spawnOnSurface;
                shapes[bindingIndex].useNormalForVelocity = useNormalForVelocity;
                attachmentTotalVolume += Physics::GetShapeVolume(shape);
                bound = true;
                attachmentBound = true;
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
            Dependency *dep = deps[i];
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
                        node->GetWorldTranslationXYZ(&this->inheritPosition.x);
                        node->GetWorldRotation(&this->inheritRotation.x);
                    }
                    return;
                }
            }
            ++i;
        } while (i < count);
    }
    inheritPosition.v = Vector3f::Zero().simd;
    const float *u = &Math::VectorUA4f::UnitW()->x;
    (&this->inheritRotation.x)[0] = u[0];
    (&this->inheritRotation.x)[1] = u[1];
    (&this->inheritRotation.x)[2] = u[2];
    (&this->inheritRotation.x)[3] = u[3];
}

// FUNCTION: 0x00542440
void GraphicsStructures::ObjectNodeEmitter::UpdateMotionFrames(bool resetPrevious)
{
    _mm_store_ps(&previousWorldPosition.x, worldPosition.v);
    previousInheritPosition.v = inheritPosition.v;
    Quaternion conjugate;
    previousInheritRotationConjugate = *inheritRotation.Conjugate(&conjugate);
    if ((emitterBlueprint->flags131 & 0x40) != 0)
    {
        if (targetNode != 0)
        {
            static_cast<ObjectNode *volatile &>(targetNode)->GetWorldTranslationXYZ(&params.v50.x);
        }
    }
    static_cast<ObjectNode *>(this)->GetWorldTranslationXYZ(&worldPosition.x);
    GetWorldRotation(&worldRotation.x);
    switch (params.alignmentMode)
    {
    case 1:
        inheritPosition.v = worldPosition.v;
        inheritRotation = worldRotation;
        break;
    case 2:
        parent->GetWorldTranslationXYZ(&inheritPosition.x);
        parent->GetWorldRotation(&inheritRotation.x);
        break;
    case 3: {
        ObjectNode *p = parent;
        while (p->parent)
        {
            p = p->parent;
        }
        p->GetWorldTranslationXYZ(&inheritPosition.x);
        p->GetWorldRotation(&inheritRotation.x);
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
        previousInheritRotationConjugate = *inheritRotation.Conjugate(&conjugate);
    }
}

// folded with 0x005B0F00
ECBase::ECString *GraphicsStructures::ObjectNodeEmitter::GetName()
{
    return ObjectNode::GetName();
}

Graphics::IRenderableNode *GraphicsStructures::ObjectNodeEmitter::vf2C()
{
    return this;
}
