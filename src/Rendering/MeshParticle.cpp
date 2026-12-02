// The original translation unit of the object 0x005AC3D0..0x005ACD50 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GraphicsStructures/DependencyList.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "Gff4/TemplateView.h"
#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

inline Resources::~Resources()
{
    Release();
}

extern const unsigned int DAT_00AF046C;

template <>
DependencyEntry &stdext::hash_map<const wchar_t *, DependencyEntry, ECBase::ECHashParams<const wchar_t *> >::operator[](
    const wchar_t *const &key);

template <> void std::vector<Resources>::push_back(const Resources &value);

typedef GraphicsStructures::DependencyList::DependencyMap DependencyMap;

template __declspec(noinline) DependencyMap::Iterator DependencyMap::Base::_Mybase::lower_bound(
    const wchar_t *const &key);

static __forceinline Gff4::ListReader ReadList(Gff4::StructReader &reader, Gff4::Field *field)
{
    if (field)
    {
        int offset = field->unk08;
        char *ptr = reader.dataPtr;
        int off = *(int *)(ptr + offset);
        if (off != -1)
        {
            unsigned int elem = static_cast<unsigned short>(field->typeWord);
            char *data = reinterpret_cast<char *>(reader.image) + reader.image->dataBase + off;
            return Gff4::ListReader(reinterpret_cast<unsigned int>(data), reinterpret_cast<unsigned int>(reader.image),
                                    reader.imageSize, elem);
        }
    }
    return Gff4::ListReader(0, 0, 0, -1);
}

static __forceinline void SetDependencyEntry(DependencyEntry *__restrict dst, const char *data, unsigned int offset)
{
    dst->data = data;
    dst->offset = offset;
}

#include "GraphicsStructures/MeshParticle.h"
#include "Math/Vector3f.h"
#include <xmmintrin.h>
#include "Quaternion.h"
#include "GraphicsStructures/EmitterParameters.h"
#include "GraphicsStructures/EmitterUpdateTask.h"

extern const double g_randomScale15;

namespace GraphicsStructures
{
unsigned int MeshParticleRandomSeed;

}

__forceinline float Dot(const Math::Vector4f &a, const Math::Vector4f &b)
{
    return a.y * b.y + a.x * b.x + a.z * b.z;
}

extern const float DAT_00AFDD34;

extern const double g_particleGravity;

static __forceinline Vector3 *AsVector3(Math::Vector4f &v)
{
    return reinterpret_cast<Vector3 *>(&v);
}

static __forceinline __m128 AddVectors(const Math::Vector4f &a, const Math::Vector4f &b)
{
    __m128 result = _mm_load_ps(&a.x);
    result = _mm_add_ps(result, b.v);
    return result;
}

static __forceinline float VectorLength(const Math::Vector4f &v)
{
    double y = v.y;
    double x = v.x;
    double z = v.z;
    return sqrtf(float(x * x + y * y + z * z));
}

static __forceinline const __m128 &RotateParticleVector(Math::Vector4f &out, const Quaternion &rotation,
                                                        Math::Vector4f &vector)
{
    return *reinterpret_cast<const __m128 *>(Quaternion::RotateVector(AsVector3(out), &rotation, AsVector3(vector)));
}

static __forceinline Math::Vector4f ScaleXYZVal(const Math::Vector4f &v, float scale)
{
    Math::Vector4f out;
    out.x = v.x * scale;
    out.y = v.y * scale;
    out.z = v.z * scale;
    return out;
}

// FUNCTION: 0x005AC3D0
bool GraphicsStructures::DependencyList::Load(const void *name)
{
    Resources resource = Resources::Find(const_cast<void *>(name), DAT_00AF046C);
    unsigned int i = 0;
    if (resource.resource == 0)
        return false;
    {
        Gff4::ImageView img;
        int size = resource.Size();
        img.unk0 = (unsigned int)resource.Data();
        img.unk4 = size;
        Gff4::StructReader root;
        img.GetRootStructReader(&root);
        Gff4::Field *f = (Gff4::Field *)root.GetTemplateView().FindFieldById(0x61a8);
        Gff4::ListReader list = ReadList(root, f);
        unsigned int count = list.first ? *(unsigned int *)list.first : 0;
        _ReadWriteBarrier();
        if (count > 0)
        {
            const wchar_t *defaultKey = 0;
            do
            {
                Gff4::StructReader elemStorage = list.GetStructElement(i);
                Gff4::StructReader &elem = (Gff4::StructReader &)elemStorage;
                Gff4::Field *f2 = (Gff4::Field *)elem.GetTemplateView().FindFieldById(0x61a9);
                const wchar_t *key = (const wchar_t *)elem.ReadStringPtr(f2, &defaultKey);
                Gff4::Field *f3 = (Gff4::Field *)elem.GetTemplateView().FindFieldById(0x61aa);
                Gff4::StructReader::ListPointer pair;
                elem.MakeListReader(&pair, f3);
                DependencyEntry *__restrict e = &dependencies[key];
                i = i + 1;
                SetDependencyEntry(e, pair.data, pair.offset);
            } while (i < count);
        }
        resources.push_back(resource);
    }
    return false;
}

// FUNCTION: 0x005AC5A0
GraphicsStructures::MeshParticle::MeshParticle()
    : position(0.0f, 0.0f, 0.0f), velocity(0.0f, 0.0f, 0.0f), age(0.0f), inverseLife(0.0f), scale(0.0f),
      rotationSpeed(0.0f), flipbookPosition(0.0f), spinAxis(0.0f, 0.0f, 0.0f)
{
    spinAngle = 0.0f;
    movementSpreadDisabled = false;
}

// FUNCTION: 0x005AC5E0
void GraphicsStructures::MeshParticle::Update(const EmitterUpdateContext *emitter, const EmitterParameters *properties,
                                              float dt)
{
    struct
    {
        Math::Vector4f offset;
        Math::Vector4f forceStep;
    } work;
    Math::Vector4f midpoint;

    if (emitter->inheritsMotion && DAT_00AFDD34 < dt)
    {
        work.offset.v = _mm_sub_ps(position.v, emitter->previousInheritPosition.v);
        position.v = RotateParticleVector(midpoint, emitter->previousInheritRotationConjugate, work.offset);
        position.v = _mm_add_ps(emitter->inheritPosition.v,
                                RotateParticleVector(work.offset, emitter->inheritRotation, position));
        velocity.v = RotateParticleVector(work.offset, emitter->previousInheritRotationConjugate, velocity);
        velocity.v = RotateParticleVector(work.offset, emitter->inheritRotation, velocity);
    }

    {
        Math::Vector4f oldVelocity(velocity.v);
        float accelerationStep = properties->acceleration * dt;
        float halfAccelerationStep = accelerationStep * 0.5;
        work.forceStep.x = properties->unkA0 * dt;
        work.forceStep.y = properties->unkA4 * dt;
        work.forceStep.z = properties->unkA8 * dt;
        midpoint.x = work.forceStep.x * 0.5;
        midpoint.y = work.forceStep.y * 0.5;
        midpoint.z = work.forceStep.z * 0.5;
        work.offset.x = position.x;
        work.offset.y = position.y;
        work.offset.z = position.z;
        velocity.v = _mm_add_ps(AddVectors(oldVelocity, ScaleXYZVal(oldVelocity, accelerationStep)), work.forceStep.v);
        midpoint.v = _mm_add_ps(ScaleXYZVal(oldVelocity, halfAccelerationStep).v, midpoint.v);
        midpoint.v = _mm_add_ps(velocity.v, ScaleXYZVal(midpoint, dt).v);
        __m128 newPosition = AddVectors(work.offset, ScaleXYZVal(midpoint, dt));
        float currentAge = age;
        position.v = newPosition;
        float previousAge = currentAge - dt;
        work.offset.x = 0.0f;
        work.offset.y = 0.0f;
        work.offset.z = (currentAge * currentAge - previousAge * previousAge) * 0.5 * g_particleGravity *
                        properties->gravityMultiplier;
        position.v = _mm_add_ps(newPosition, work.offset.v);
    }

    if (properties->flags1 & 0x40)
    {
        work.forceStep.v = _mm_sub_ps(properties->v50.v, position.v);
        float distance = VectorLength(work.forceStep);
        __m128 direction;
        if (DAT_00AFDD34 > distance)
        {
            direction = Vector3::Normalized(&work.offset, &velocity)->v;
        }
        else
        {
            float inverseDistance = 1.0f / distance;
            work.offset.x = inverseDistance;
            work.offset.y = inverseDistance;
            work.offset.z = inverseDistance;
            direction = _mm_mul_ps(_mm_load_ps(&work.offset.x), work.forceStep.v);
        }
        work.forceStep.v = direction;
        if (properties->targetRadius == -1.0f)
        {
            float s = properties->targetAttraction * dt;
            __m128 start = _mm_load_ps(&position.x);
            work.offset.x = static_cast<volatile float &>(work.forceStep.x) * s;
            work.offset.y = static_cast<volatile float &>(work.forceStep.y) * s;
            work.offset.z = work.forceStep.z * s;
            position.v = _mm_add_ps(start, work.offset.v);
        }
        else if (properties->targetRadius > distance)
        {
            float s = (1.0f - distance / properties->targetRadius) * properties->targetAttraction * dt;
            __m128 start = _mm_load_ps(&position.x);
            work.offset.x = s * work.forceStep.x;
            work.offset.y = static_cast<volatile float &>(work.forceStep.y) * s;
            work.offset.z = s * work.forceStep.z;
            position.v = _mm_add_ps(start, work.offset.v);
        }
        if (properties->flags2 & 1)
        {
            const Vector3 *velocity3 = AsVector3(velocity);
            if (distance <
                sqrtf((velocity3->y * velocity3->y + velocity3->x * velocity3->x) + velocity3->z * velocity3->z) * dt)
            {
                age = -1.0f;
            }
        }
    }
}

const double g_particleGravity = -9.8f;

// From src/Rendering/0x005AC9A0_GraphicsStructures_MeshParticle_InitRoll.cpp
// FUNCTION: 0x005AC9A0
void GraphicsStructures::MeshParticle::InitRoll(void *unused, const EmitterParams *params, float base, float range,
                                                const Quaternion *emitterRotation)
{
    const EmitterParameters *emitterParams = reinterpret_cast<const EmitterParameters *>(params);
    Math::Vector4f r;
    const Math::Vector4f axis(*reinterpret_cast<const __m128 *>(Quaternion::RotateVector(
        reinterpret_cast<Vector3 *>(&r), emitterRotation, reinterpret_cast<const Vector3 *>(&emitterParams->vC0))));
    MeshParticleRandomSeed = MeshParticleRandomSeed * 0x343fd + 0x269ec3;
    unsigned int uVar5 = MeshParticleRandomSeed >> 0x10;
    _mm_store_ps(&spinAxis.x, axis.v);
    float t = (float)((double)(int)(uVar5 & 0x7fff) * g_randomScale15 - 1.0);
    spinAngle = t * range + base;
}

// From
// src/Rendering/0x005ACA20_GraphicsStructures_MeshParticle_GetOrientation.cpp
// FUNCTION: 0x005ACA20
void GraphicsStructures::MeshParticle::GetOrientation(float *outQuat, const float *dir)
{
    float len2 = Dot(velocity, velocity);
    Quaternion q;
    Quaternion local_10;
    typedef Quaternion *(__cdecl * FromToWithResult)(Quaternion *, const Vector3 *, const Vector3 *);
    Quaternion *pq;
    if (len2 > 0.0f)
    {
        pq = reinterpret_cast<FromToWithResult>(static_cast<Quaternion (*)(const Vector3 *, const Vector3 *)>(
            &Quaternion::FromTo))(&q, (const Vector3 *)dir, (const Vector3 *)&velocity.x);
    }
    else
    {
        pq = reinterpret_cast<FromToWithResult>(static_cast<Quaternion (*)(const Vector3 *, const Vector3 *)>(
            &Quaternion::FromTo))(&q, (Vector3 *)&Vector3f::UnitZ(), (const Vector3 *)dir);
    }
    outQuat[0] = pq->x;
    outQuat[1] = pq->y;
    outQuat[2] = pq->z;
    outQuat[3] = pq->w;
    Quaternion *b = q.FromAxisAngle(&spinAxis.x, spinAngle);
    Quaternion *m = Quaternion::Multiply(&local_10, *(Quaternion *)outQuat, *b);
    outQuat[0] = m->x;
    outQuat[1] = m->y;
    outQuat[2] = m->z;
    outQuat[3] = m->w;
}

// The component pointers preserve the x87 operand load order.
static __forceinline Math::Vector4f FirstSpreadAxis(const Math::Vector4f &direction, const Math::Vector4f &velocity,
                                                    const float *directionZ, const float *velocityY,
                                                    const float *velocityZ)
{
    Math::Vector4f axis;
    axis.x = direction.y * velocity.z - direction.z * velocity.y;
    axis.y = velocityY[-1] * directionZ[0] - velocityY[1] * directionZ[-2];
    axis.z = velocityZ[-1] * directionZ[-2] - velocityZ[-2] * direction.y;
    return Math::Vector4f(axis.v);
}

static __forceinline Math::Vector4f CrossSpreadAxis(const Math::Vector4f &velocity, const Math::Vector4f &axis)
{
    Math::Vector4f cross;
    cross.x = velocity.y * axis.z - velocity.z * axis.y;
    cross.y = velocity.z * axis.x - velocity.x * axis.z;
    cross.z = velocity.x * axis.y - velocity.y * axis.x;
    return Math::Vector4f(cross.v);
}

// FUNCTION: 0x005ACB00
void GraphicsStructures::MeshParticle::ApplyMovementSpread(const EmitterParameters *parameters,
                                                           const EmitterUpdateContext *__restrict emitter, float dt)
{
    unsigned int seed = MeshParticleRandomSeed * 0x343fd + 0x269ec3;
    MeshParticleRandomSeed = seed;
    int sample = (seed >> 16) & 0x7fff;
    float roll = (float)((double)sample * 3.0518509447574615e-05);
    float chance = parameters->invMovementSpreadUpdateDelay * dt;
    if (roll <= chance)
    {
        Math::Vector4f *v = &velocity;
        Math::Vector4f firstAxis;
        Math::Vector4f secondAxis;
        Math::Vector4f rotated;
        firstAxis.v = FirstSpreadAxis(emitter->vectors[1], *v, &emitter->vectors[1].v.m128_f32[2], &v->v.m128_f32[1],
                                      &v->v.m128_f32[2])
                          .v;
        secondAxis.v = CrossSpreadAxis(*v, firstAxis).v;

        if (parameters->movementSpreadX != 0.0f)
        {
            unsigned int next = seed * 0x343fd + 0x269ec3;
            MeshParticleRandomSeed = next;
            int bits = (next >> 16) & 0x7fff;
            float angle = (float)((double)bits * g_randomScale15 - 1.0) * parameters->movementSpreadX;
            Vector3 *result =
                Vector3::RotateAboutAxis(reinterpret_cast<Vector3 *>(&rotated), reinterpret_cast<const Vector3 *>(v),
                                         reinterpret_cast<const Vector3 *>(&firstAxis), angle);
            v->v = *reinterpret_cast<const __m128 *>(result);
        }
        if (parameters->movementSpreadY != 0.0f)
        {
            unsigned int next = MeshParticleRandomSeed * 0x343fd + 0x269ec3;
            MeshParticleRandomSeed = next;
            int bits = (next >> 16) & 0x7fff;
            float angle = (float)((double)bits * g_randomScale15 - 1.0) * parameters->movementSpreadY;
            Vector3 *result =
                Vector3::RotateAboutAxis(reinterpret_cast<Vector3 *>(&rotated), reinterpret_cast<const Vector3 *>(v),
                                         reinterpret_cast<const Vector3 *>(&secondAxis), angle);
            v->v = *reinterpret_cast<const __m128 *>(result);
        }
    }
}

// Keep the spin multiplier as a 32-bit x87 operand.
#pragma float_control(precise, off, push)

// FUNCTION: 0x005ACCE0
void GraphicsStructures::MeshParticle::UpdateSpinAndMovementSpread(void *emitter, void *params, float dt)
{
    EmitterParameters *parameters = static_cast<EmitterParameters *>(params);
    if (!movementSpreadDisabled)
    {
        if (parameters->movementSpreadX != 0.0f || parameters->movementSpreadY != 0.0f)
        {
            ApplyMovementSpread(parameters, static_cast<EmitterUpdateContext *>(emitter), dt);
        }
    }
    if (parameters->rotationalAcceleration != 0.0f)
    {
        rotationSpeed = rotationSpeed + parameters->rotationalAcceleration * dt;
    }
    spinAngle = dt * rotationSpeed * 6.283185482025146484375f + spinAngle;
}

#pragma float_control(pop)

const double g_randomScale15 = 0.00006103702f;
