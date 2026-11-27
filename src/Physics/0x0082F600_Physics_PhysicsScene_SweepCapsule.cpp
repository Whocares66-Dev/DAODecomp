#ifndef WIN32
#define WIN32
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#pragma include_alias("NxMat34.h", \
    "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxPhysics.h>
#pragma pop_macro("max")
#pragma pop_macro("min")
#include <xmmintrin.h>
#include "Physics/PhysicsScene.h"
#include "Physics/PhysicsManager.h"
#include "Physics/PhysicsObject.h"
#include "Math/CollisionOutputParameter.h"
#include "Multithreading/ScopedLock.h"

namespace Physics {
struct __declspec(align(16)) SweepVec3 {
    float x, y, z, w;
    __forceinline SweepVec3() {}
    __forceinline SweepVec3(float a, float b, float c) : x(a), y(b), z(c) {}
    __forceinline SweepVec3 operator+(const SweepVec3& v) const {
        SweepVec3 r;
        *(__m128*)&r = _mm_add_ps(*(const __m128*)this, *(const __m128*)&v);
        return r;
    }
    __forceinline SweepVec3 operator-(const SweepVec3& v) const {
        __m128 b = *(const __m128*)&v;
        b = _mm_sub_ps(*(const __m128*)this, b);
        SweepVec3 r;
        *(__m128*)&r = b;
        return r;
    }
};

PhysicsObject* __cdecl GetActorOwner(NxActor* actor);
unsigned int __cdecl GetActorObjectId(NxActor* actor);
int __cdecl GetActorRoomId(NxActor* actor);
int __cdecl GetActorSoundMaterial(NxActor* actor);
NxVec3 __cdecl ToNxVec3(const SweepVec3& v);
SweepVec3 __cdecl ToNxVec3(const NxVec3& v);
}

inline Math::CollisionOutputParameter::~CollisionOutputParameter() {}

template <>
__declspec(noalias) void std::vector<Math::CollisionOutputParameter>::push_back(
    const Math::CollisionOutputParameter& value);

template <>
inline __declspec(noinline) void std::vector<NxSweepQueryHit>::_Tidy() throw()
{
    if (_Myfirst != 0) {
        _Destroy(_Myfirst, _Mylast);
        this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myfirst = 0, _Mylast = 0, _Myend = 0;
}

template <>
inline ECBase::ECDynArray<NxSweepQueryHit>::~ECDynArray() throw() {}

template <>
void ECBase::ECDynArray<NxSweepQueryHit>::Clear(bool release);

template <>
inline Physics::PhysicsScene::PhysicsEntityReport<NxSweepQueryHit>::~PhysicsEntityReport() {}

template <>
Physics::PhysicsScene::PhysicsEntityReport<NxSweepQueryHit>::PhysicsEntityReport(const std::vector<unsigned int>* ignoredIds)
    : entities(0)
{
    this->ignoredIds = ignoredIds;
}

static __forceinline int ReadOwnerSimulatable(Physics::PhysicsObject* object)
{
    typedef int(__thiscall * Call)(Physics::PhysicsObject*);
    return reinterpret_cast<Call>((*reinterpret_cast<void***>(object))[0x48 / 4])(object);
}

static __forceinline void SetHitPosition(Math::CollisionOutputParameter& e, const Physics::SweepVec3& v)
{
    e.f8 = v.x;
    e.fC = v.y;
    e.f10 = v.z;
    e.i4 |= 1;
}

static __forceinline void SetHitNormal(Math::CollisionOutputParameter& e, const Physics::SweepVec3& v)
{
    e.f14 = v.x;
    e.f18 = v.y;
    e.f1C = v.z;
    e.i4 |= 2;
}

// FUNCTION: 0x0082F600
bool Physics::PhysicsScene::SweepCapsule(void* hitsPtr, const float* startPtr, const float* endPtr, float radius, unsigned mask, void* filterArg)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    PhysicsEntityReport<NxSweepQueryHit> report(static_cast<const std::vector<unsigned int>*>(filterArg));
    NxCapsule capsule(NxSegment(ToNxVec3(*reinterpret_cast<const SweepVec3*>(startPtr)), ToNxVec3(*reinterpret_cast<const SweepVec3*>(startPtr) + SweepVec3(0.0f, 0.0f, 0.1f))), radius);
    NxGroupsMask filter;
    filter.bits0 = mask;
    filter.bits1 = 0;
    filter.bits2 = 0;
    filter.bits3 = 0;
    report.entities.Clear(false);
    mutex.Lock(-1);
    PhysicsManager::Get()->Lock(true);
    PushFilter(true, filter, filter);
    PushFilterOps(0, 0, 0);
    unsigned int n = report.entities.InlineSize();
    nxScene->linearCapsuleSweep(capsule, ToNxVec3(*reinterpret_cast<const SweepVec3*>(endPtr) - *reinterpret_cast<const SweepVec3*>(startPtr)), 11, 0, n, 0, &report, 0xffffffff, &filter);
    PopFilterOps();
    PopFilter();
    PhysicsManager::Get()->Unlock();
    mutex.Unlock();
    NxSweepQueryHit* finish;
    NxSweepQueryHit* begin;
    report.entities.GetRange(&begin, &finish);
    while (begin != finish) {
        if (begin->hitShape->userData) {
            Math::CollisionOutputParameter e;
            NxActor* actor = &begin->hitShape->getActor();
            PhysicsObject* owner = GetActorOwner(actor);
            if (owner) {
                e.i24 = ReadOwnerSimulatable(owner);
                e.i4 |= 8;
            }
            SetHitPosition(e, ToNxVec3(begin->point));
            SetHitNormal(e, ToNxVec3(begin->normal));
            e.i20 = mask;
            e.i4 |= 4;
            e.i28 = GetActorObjectId(actor);
            e.i4 |= 16;
            e.i34 = GetActorRoomId(actor);
            e.i38 = GetActorSoundMaterial(actor);
            static_cast<ECBase::ECDynArray<Math::CollisionOutputParameter>*>(hitsPtr)->push_back(e);
        }
        ++begin;
    }
    return static_cast<ECBase::ECDynArray<Math::CollisionOutputParameter>*>(hitsPtr)->InlineSize() > 0;
}
