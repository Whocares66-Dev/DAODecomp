// Physics::PhysicsScene's source file: the object at 0x00820EA0..0x0082FF70 in
// the exe, its functions in ascending exe address order.
#include "PCH/PhysicsPCH.h"
#include "Math/MathEpsilon.h"
#ifndef WIN32
#define WIN32
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#pragma include_alias(                                                                                                 \
    "NxMat34.h",                                                                                                       \
    "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxPhysics.h>
#include <NxController.h>
#include <NxControllerManager.h>
#include <NxCapsuleController.h>
#include <NxBoxController.h>
#pragma pop_macro("max")
#pragma pop_macro("min")
#include <xmmintrin.h>
#include <float.h>
#include <limits>
#include <math.h>
#include <string.h>
#include <stdlib.h>
#include "Physics/PhysicsScene.h"
#include "Physics/PhysicsManager.h"
#include "Physics/PhysicsAllocator.h"
#include "Physics/PhysicsActorPairFiltering.h"
#include "Physics/PhysicsActor.h"
#include "Physics/PhysicsCloth.h"
#include "Physics/PhysicsControllerCapsule.h"
#include "Physics/PhysicsControllerBox.h"
#include "Physics/SCtrlCapsuleDesc.h"
#include "Physics/PhysicsControllerHitReport.h"
#include "Physics/ISimulatable.h"
#include "Physics/ISimulatableNode.h"
#include "Physics/MaterialPrototype.h"
#include "Physics/PhysicsObject.h"
#include "Physics/PhysicsTrigger.h"
#include "Physics/PhysicsNxActorVariableSet.h"
#include "Physics/PhysicsNxClothVariableSet.h"
#include "Physics/UserDataEncoder.h"
#pragma include_alias(                                                                                                 \
    "NXU_schema.h",                                                                                                    \
    "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/Tools/NxuStream2/NXU_schema.h")
#include "NXU_schema.h"
#include "Physics/RaycastReportClosest.h"
#include "Physics/RaycastReportAll.h"
#include "Physics/RaycastReportRay.h"
#include "Pathfinding/Grid.h"
#include "EC/ITimer.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include "Quaternion.h"
#include "Math/CollisionOutputParameter.h"
#include "CClientOptions.h"
#include "Gff4/StructReader.h"
#include <Multithreading/ScopedLock.h>
#include "ECBase/ECDynArrayOps.h"

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

namespace Physics
{
class PhysicsNxActorVariableSet_Unknown16;
}

template __declspec(noinline) void std::vector<Physics::PhysicsNxActorVariableSet<NxMat34> *>::resize(size_type);
template __declspec(noinline) void std::vector<Physics::PhysicsNxActorVariableSet<NxQuat> *>::resize(size_type);
template __declspec(noinline) void std::vector<Physics::PhysicsNxActorVariableSet<NxVec3> *>::resize(size_type);
template __declspec(noinline) void std::vector<Physics::PhysicsNxActorVariableSet_Unknown16 *>::resize(size_type);
template __declspec(noinline) void std::vector<Physics::PhysicsNxClothVariableSet<float> *>::resize(size_type);

namespace Physics
{
template <class T> void VariableSetPool<T>::Release(T **item)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int index = items.IndexOf(*item);
    if (index == 0xffffffff)
        return;
    if (index >= count)
        return;
    (*item)->~T();
    --count;
    items[index] = items[count];
    items[count] = *item;
    *item = 0;
}

template <class T> void VariableSetPool<T>::ReleaseAll()
{
    unsigned int i = 0;
    if (count > 0)
    {
        do
        {
            T **item = i < items.InlineSize() ? items.RawFirst() + i : &ECBase::ECDynArray<T *>::s_default;
            Release(item);
            ++i;
        } while (i < count);
    }
    count = 0;
}

template <class T> VariableSetPool<T>::~VariableSetPool()
{
    ReleaseAll();
    for (unsigned int i = 0; i < blocks.size(); ++i)
    {
        ::operator delete(blocks[i]);
    }
}

template <class T> bool VariableSetPool<T>::Grow(unsigned int count)
{
    unsigned int n = count;
    if (count <= 1)
    {
        n = 1;
    }
    T *p = static_cast<T *>(::operator new(n * sizeof(T)));
    if (p == 0)
    {
        return false;
    }
    blocks.push_back(p);
    unsigned int used = items.InlineSize();
    items.resize(used + n);
    for (unsigned int i = 0; i < n; ++i)
    {
        items[used + i] = &p[i];
    }
    return true;
}

template <class T> T *VariableSetPool<T>::Allocate()
{
    T *result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1))
    {
        unsigned int size = items.InlineSize();
        unsigned int idx = count;
        if (idx < size)
        {
            count = idx + 1;
            result = items[idx];
        }
        else
        {
            if (size <= 1)
            {
                size = 1;
            }
            if (Grow(size))
            {
                idx = count;
                count = idx + 1;
                result = *static_cast<T **>(items.At(idx));
            }
        }
        lock.Unlock();
    }
    return result;
}

template <> void VariableSetPool<PhysicsNxActorVariableSet<NxMat34> >::Release(PhysicsNxActorVariableSet<NxMat34> **);
template <> void VariableSetPool<PhysicsNxActorVariableSet<NxQuat> >::Release(PhysicsNxActorVariableSet<NxQuat> **);
template <> void VariableSetPool<PhysicsNxActorVariableSet<NxVec3> >::Release(PhysicsNxActorVariableSet<NxVec3> **);
template <> void VariableSetPool<PhysicsNxActorVariableSet_Unknown16>::Release(PhysicsNxActorVariableSet_Unknown16 **);
template <> void VariableSetPool<PhysicsNxClothVariableSet<float> >::Release(PhysicsNxClothVariableSet<float> **);
template <> void VariableSetPool<PhysicsNxActorVariableSet<NxMat34> >::ReleaseAll();
template <> void VariableSetPool<PhysicsNxActorVariableSet<NxQuat> >::ReleaseAll();
template <> void VariableSetPool<PhysicsNxActorVariableSet<NxVec3> >::ReleaseAll();
template <> void VariableSetPool<PhysicsNxActorVariableSet_Unknown16>::ReleaseAll();
template <> void VariableSetPool<PhysicsNxClothVariableSet<float> >::ReleaseAll();
template <> VariableSetPool<PhysicsNxActorVariableSet<NxMat34> >::~VariableSetPool();
template <> VariableSetPool<PhysicsNxActorVariableSet<NxQuat> >::~VariableSetPool();
template <> VariableSetPool<PhysicsNxActorVariableSet<NxVec3> >::~VariableSetPool();
template <> VariableSetPool<PhysicsNxActorVariableSet_Unknown16>::~VariableSetPool();
template <> VariableSetPool<PhysicsNxClothVariableSet<float> >::~VariableSetPool();
template <> bool VariableSetPool<PhysicsNxActorVariableSet<NxMat34> >::Grow(unsigned int count);
template <> PhysicsNxActorVariableSet<NxMat34> *VariableSetPool<PhysicsNxActorVariableSet<NxMat34> >::Allocate();
template <> bool VariableSetPool<PhysicsNxActorVariableSet<NxQuat> >::Grow(unsigned int count);
template <> PhysicsNxActorVariableSet<NxQuat> *VariableSetPool<PhysicsNxActorVariableSet<NxQuat> >::Allocate();
template <> bool VariableSetPool<PhysicsNxActorVariableSet<NxVec3> >::Grow(unsigned int count);
template <> PhysicsNxActorVariableSet<NxVec3> *VariableSetPool<PhysicsNxActorVariableSet<NxVec3> >::Allocate();
template <> bool VariableSetPool<PhysicsNxActorVariableSet_Unknown16>::Grow(unsigned int count);
template <> bool VariableSetPool<PhysicsNxClothVariableSet<float> >::Grow(unsigned int count);
template <> PhysicsNxClothVariableSet<float> *VariableSetPool<PhysicsNxClothVariableSet<float> >::Allocate();
template <> VariableSetPool<PhysicsNxActorVariableSet<NxMat34> >::VariableSetPool(unsigned int capacity);
template <> PhysicsNxActorVariableSet<NxMat34> *VariableSetPool<PhysicsNxActorVariableSet<NxMat34> >::Acquire();
template <> VariableSetPool<PhysicsNxActorVariableSet<NxQuat> >::VariableSetPool(unsigned int capacity);
template <> PhysicsNxActorVariableSet<NxQuat> *VariableSetPool<PhysicsNxActorVariableSet<NxQuat> >::Acquire();
template <> VariableSetPool<PhysicsNxActorVariableSet<NxVec3> >::VariableSetPool(unsigned int capacity);
template <> PhysicsNxActorVariableSet<NxVec3> *VariableSetPool<PhysicsNxActorVariableSet<NxVec3> >::Acquire();
template <> VariableSetPool<PhysicsNxActorVariableSet_Unknown16>::VariableSetPool(unsigned int capacity);
template <> VariableSetPool<PhysicsNxClothVariableSet<float> >::VariableSetPool(unsigned int capacity);
template <> PhysicsNxClothVariableSet<float> *VariableSetPool<PhysicsNxClothVariableSet<float> >::Acquire();

template <class T> T *VariableSetPool<T>::Acquire()
{
    T *p = Allocate();
    if (p != 0)
    {
        new (p) T();
    }
    return p;
}

template <class T>
VariableSetPool<T>::VariableSetPool(unsigned int capacity) : blocks(0), items(0), count(0), mutex(false, 0)
{
    if (capacity > 0)
    {
        Grow(capacity);
    }
}

// Folded with Stub::GetDword_0x4 (0x00A222A0).
template <class T> NxActor *PhysicsNxActorVariableSet<T>::GetNxActor()
{
    return nxActor;
}

template NxActor *PhysicsNxActorVariableSet<NxMat34>::GetNxActor();
template NxActor *PhysicsNxActorVariableSet<NxQuat>::GetNxActor();
template NxActor *PhysicsNxActorVariableSet<NxVec3>::GetNxActor();
} // namespace Physics

template __declspec(noinline) void std::vector<Physics::ActorUserRecord>::resize(size_type);

template __declspec(noinline) void std::vector<Physics::ShapeUserRecord>::resize(size_type);

template <> ECBase::ECDynArray<Physics::ShapeUserRecord>::ECDynArray(unsigned int count);

template <> ECBase::ECDynArray<Physics::ActorUserRecord>::ECDynArray(unsigned int count);

template <> ECBase::ECDynArray<Physics::ActorUserRecord>::~ECDynArray();

template <> inline __declspec(noinline) ECBase::ECDynArray<Physics::ShapeUserRecord>::~ECDynArray()
{
}

extern CClientOptions *g_ClientOptions;

namespace
{
float DAT_00c398dc = std::numeric_limits<float>::infinity();
double DAT_00c398e0 = std::numeric_limits<double>::infinity();
} // namespace

// FUNCTION: 0x00AD36F0 `anonymous namespace'::`dynamic initializer for 'DAT_00c398dc''
// FUNCTION: 0x00AD3700 `anonymous namespace'::`dynamic initializer for 'DAT_00c398e0''

// The CRT registers the filter's destructor at startup (0x00AD3710). Its vptr is already
// present in the data image before any PhysicsScene is constructed.
Physics::PhysicsActorPairFiltering Physics::PhysicsScene::s_actorPairFiltering;

Physics::VariableSetPool<Physics::PhysicsNxActorVariableSet<NxMat34> > Physics::PhysicsScene::s_nxMat34VariableSetPool(
    30);

Physics::VariableSetPool<Physics::PhysicsNxActorVariableSet<NxQuat> > Physics::PhysicsScene::s_nxQuatVariableSetPool(
    30);

Physics::VariableSetPool<Physics::PhysicsNxActorVariableSet<NxVec3> > Physics::PhysicsScene::s_nxVec3VariableSetPool(
    30);

Physics::VariableSetPool<Physics::PhysicsNxActorVariableSet_Unknown16> Physics::PhysicsScene::
    s_nxUnknown16VariableSetPool(30);

Physics::VariableSetPool<Physics::PhysicsNxClothVariableSet<float> > Physics::PhysicsScene::
    s_nxClothFloatVariableSetPool(30);

namespace Physics
{
struct __declspec(align(16)) AlignedVec3
{
    float x, y, z, w;
    ~AlignedVec3()
    {
    }
};

struct __declspec(align(16)) StaticVec3
{
    float x, y, z, w;
    __forceinline const float *data() const
    {
        return &x;
    }
    __forceinline StaticVec3 operator*(float scale) const
    {
        StaticVec3 v;
        v.x = x * scale;
        v.y = y * scale;
        v.z = z * scale;
        return v;
    }
};

PhysicsActor *__cdecl GetActorOwner(NxActor *actor);

int __cdecl GetActorSoundMaterial(NxActor *actor);

int __cdecl GetActorRoomId(NxActor *actor);

unsigned int __cdecl GetActorObjectId(NxActor *actor);

void __cdecl DestroyActorUserRecord(NxActor *actor);

void __cdecl DestroyShapeUserRecord(NxShape *shape);

void __cdecl SetActorSoundMaterial(NxActor *actor, int soundMaterial);

void __fastcall EraseAndDeleteMaterialRecord(ECBase::ECHashMap<unsigned int, MaterialPrototype *> *table,
                                             const unsigned int *unused, const unsigned int &key);

int __cdecl ToNxEnum(int *mode);

NxHeightFieldAxis __cdecl ToNxControllerUpAxis(int *axis);

double *__cdecl ToNxExtendedVec3(double *out, const float *in);

NxVec3 __cdecl ToNxVec3(const float *src);

Vector3f __cdecl ToNxVec3(const NxVec3 &v);

void *__cdecl ToNxQuat(void *out, void *in);

} // namespace Physics

struct PhysicsVecOutSlot
{
    void *ptr;
};

static __forceinline void *__cdecl operator new(size_t, PhysicsVecOutSlot slot) throw()
{
    return slot.ptr;
}

static __forceinline void FromNxVec3Into(Math::Vector4f *out, const NxVec3 &v)
{
    PhysicsVecOutSlot slot = {out};
    ::new (slot) Vector3f(Physics::ToNxVec3(v));
}

static inline void SetHitPoint(Math::CollisionOutputParameter *out, const Vector3f &v)
{
    *(NxVec3 *)&out->point = *(const NxVec3 *)&v;
    out->writtenFields |= 1;
}

static inline void SetHitNormal(Math::CollisionOutputParameter *out, const Vector3f &v)
{
    *(NxVec3 *)&out->normal = *(const NxVec3 *)&v;
    out->writtenFields |= 2;
}

static __forceinline void AssignVec3(Math::Vector4f &dst, const NxVec3 &src)
{
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
}

static __forceinline Physics::ActorUserRecord *ActorRecordsData(ECBase::ECDynArray<Physics::ActorUserRecord> &arr)
{
    if (arr.RawFirst() && arr.Count())
    {
        if (!(0 < arr.Count()))
            _invalid_parameter_noinfo();
        return arr.RawFirst();
    }
    return &ECBase::ECDynArray<Physics::ActorUserRecord>::s_default;
}

static __forceinline Physics::ShapeUserRecord *ShapeRecordsData(ECBase::ECDynArray<Physics::ShapeUserRecord> &arr)
{
    unsigned int n = arr.Count();
    return 0U < n ? arr.RawFirst() : &ECBase::ECDynArray<Physics::ShapeUserRecord>::s_default;
}

static __forceinline void SubtractVec(__m128 &d, const __m128 &o, const __m128 &e)
{
    d = _mm_sub_ps(e, o);
}

struct __declspec(align(16)) CapsuleVec
{
    float x, y, z, w;
    __forceinline CapsuleVec()
    {
    }
    __forceinline CapsuleVec(__m128 v)
    {
        *(__m128 *)this = v;
    }
    __forceinline CapsuleVec operator+(const CapsuleVec &b) const
    {
        return CapsuleVec(_mm_add_ps(*(__m128 *)this, *(__m128 *)&b));
    }
};

static __forceinline const ::Vector3 &DivideCapsuleVec(const CapsuleVec &v, float s, CapsuleVec &out)
{
    return *static_cast<const ::Vector3 *>(::Vector3::DivideScalar(&out, const_cast<CapsuleVec *>(&v), s));
}

struct ControllerHitReportBlock
{
    int unk0;
    Physics::PhysicsControllerHitReport report;
    __forceinline ControllerHitReportBlock() : unk0(0), report()
    {
    }
};

// Out-of-line VC8 template members as the exe calls them.
template <>
inline __declspec(noinline) std::pair<std::multiset<Physics::PhysicsActor *>::const_iterator, bool>::pair()
    : first(), second()
{
}

template __declspec(noinline) unsigned int std::map<ECBase::ECString, unsigned int>::_Mybase::erase(
    const ECBase::ECString &key);

template __declspec(noinline) void std::vector<bool>::push_back(bool value);

template __declspec(noinline) void std::vector<bool>::pop_back();

template __declspec(noinline) std::vector<bool>::reference std::vector<bool>::back();

template __declspec(noinline) bool std::_Vb_const_iterator<std::vector<bool> >::operator*() const;

template __declspec(noinline) void std::vector<NxGroupsMask>::push_back(const NxGroupsMask &value);

// 0x00823A00 (89 bytes): DAOAddressLibrary names this std::vector<NxGroupsMask>::back;
// its body is ECDynArray<NxGroupsMask>::Back (returns s_default when empty).
template <> inline __declspec(noinline) NxGroupsMask &std::vector<NxGroupsMask>::back()
{
    return this->size() ? *(this->end() - 1) : ECBase::ECDynArray<NxGroupsMask>::s_default;
}

// 0x00823A60 (105 bytes): DAOAddressLibrary names this std::vector<?>::back;
// its body is ECDynArray<FilterOps>::Back (returns s_default when empty).
template <> inline __declspec(noinline) Physics::FilterOps &std::vector<Physics::FilterOps>::back()
{
    return this->size() ? *(this->end() - 1) : ECBase::ECDynArray<Physics::FilterOps>::s_default;
}

template __declspec(noinline) void std::vector<Physics::FilterOps>::push_back(const Physics::FilterOps &value);

template <> __declspec(nothrow) void std::vector<Physics::Contact>::_Tidy();

template <> inline ECBase::ECDynArray<Physics::Contact>::~ECDynArray()
{
}

template __declspec(noinline) __declspec(noalias) void std::vector<NxShapeDesc *>::push_back(NxShapeDesc *const &_Val);

template <class T> void DefaultSet<T>::Insert(const T *value)
{
    set.insert(*value);
}

template <>
unsigned int Physics::PhysicsScene::PhysicsEntityReport<NxSweepQueryHit>::GetObjectId(NxSweepQueryHit entity);

template <> unsigned int Physics::PhysicsScene::PhysicsEntityReport<NxShape *>::GetObjectId(NxShape *shape);

// Folded with Stub::ReturnZero_4 (0x009BD510).
template <> unsigned int Physics::PhysicsScene::PhysicsEntityReport<unsigned int>::GetObjectId(unsigned int)
{
    return 0;
}

template <>
bool Physics::PhysicsScene::PhysicsEntityReport<unsigned int>::onEvent(unsigned int count, unsigned int *items);

template <>
Physics::PhysicsScene::PhysicsEntityReport<unsigned int>::PhysicsEntityReport(
    const std::vector<unsigned int> *ignoredIds);

template <>
bool Physics::PhysicsScene::PhysicsEntityReport<NxSweepQueryHit>::onEvent(unsigned int count, NxSweepQueryHit *hits);

template <>
Physics::PhysicsScene::PhysicsEntityReport<NxSweepQueryHit>::PhysicsEntityReport(
    const std::vector<unsigned int> *ignoredIds);

template <> bool Physics::PhysicsScene::PhysicsEntityReport<NxShape *>::onEvent(unsigned int count, NxShape **items);

template <>
Physics::PhysicsScene::PhysicsEntityReport<NxShape *>::PhysicsEntityReport(const std::vector<unsigned int> *ignoredIds);

template <> Physics::PhysicsScene::PhysicsEntityReport<NxSweepQueryHit>::~PhysicsEntityReport();

template <> DefaultSet<Physics::PhysicsActor *>::Iterator DefaultSet<Physics::PhysicsActor *>::Erase(Iterator &it);

template <> Physics::PhysicsScene::PhysicsEntityReport<NxShape *>::~PhysicsEntityReport();

template <> Physics::PhysicsScene::PhysicsEntityReport<unsigned int>::~PhysicsEntityReport();

template <>
DefaultSet<Physics::PhysicsActor *>::Iterator DefaultSet<Physics::PhysicsActor *>::Find(
    Physics::PhysicsActor *const &key);

// Forward declarations for template specializations defined in GOG order below.
template <> void *ECBase::ECDynArray<Physics::PhysicsNxActorVariableSet<NxMat34> *>::At(unsigned int);
template <> void *ECBase::ECDynArray<Physics::PhysicsNxActorVariableSet<NxQuat> *>::At(unsigned int);
template <> void *ECBase::ECDynArray<Physics::PhysicsNxActorVariableSet<NxVec3> *>::At(unsigned int);
template <> void *ECBase::ECDynArray<Physics::PhysicsNxClothVariableSet<float> *>::At(unsigned int);
template <> void ECBase::ECDynArray<NxActor *>::RemoveValue(NxActor *const &);
template <> void ECBase::ECDynArray<NxTriangleMesh *>::RemoveValue(NxTriangleMesh *const &);
template <> void ECBase::ECDynArray<NxSweepQueryHit>::Clear(bool release);
typedef stdext::hash_map<unsigned int, Physics::MaterialPrototype *, ECBase::ECHashParams<unsigned int> >
    MaterialPrototypeHashMap;
template <> Physics::MaterialPrototype *&MaterialPrototypeHashMap::operator[](const unsigned int &);
template <> void MaterialPrototypeHashMap::_Mybase::clear();

// FUNCTION: 0x00539F50 std::vector<Math::CollisionOutputParameter>::push_back

// The SDK classes' inline virtuals, emitted with the vftables CreateController
// and the raycasts store.
// FUNCTION: 0x00820EA0 NxControllerDesc::setToDefault

// FUNCTION: 0x00820EE0 NxControllerDesc::isValid

// FUNCTION: 0x00820F10 NxCapsuleControllerDesc::setToDefault

// FUNCTION: 0x00820F70 NxBoxControllerDesc::setToDefault

// FUNCTION: 0x00820FC0
template <> unsigned int Physics::PhysicsScene::PhysicsEntityReport<NxShape *>::GetObjectId(NxShape *shape)
{
    return Physics::GetActorObjectId(&shape->getActor());
}

// FUNCTION: 0x00820FE0
template <>
unsigned int Physics::PhysicsScene::PhysicsEntityReport<NxSweepQueryHit>::GetObjectId(NxSweepQueryHit entity)
{
    return Physics::GetActorObjectId(&entity.hitShape->getActor());
}

// FUNCTION: 0x00821000
bool Physics::PhysicsScene::vfunction28()
{
    return !unk189;
}

// FUNCTION: 0x00821010
void Physics::PhysicsScene::vfunction29(bool value)
{
    unk189 = value;
}

// FUNCTION: 0x00821020
void Physics::PhysicsScene::SetMuteActorPoseErrors(bool value)
{
    muteActorPoseErrors = value;
}

// FUNCTION: 0x00821030
void Physics::PhysicsScene::Pause()
{
    paused = true;
}

// FUNCTION: 0x00821040
void Physics::PhysicsScene::Resume()
{
    paused = false;
}

// FUNCTION: 0x00821050
bool Physics::PhysicsScene::GetPromoteStaticToKinematic()
{
    return promoteStaticToKinematic;
}

// FUNCTION: 0x00821060
void Physics::PhysicsScene::SetPromoteStaticToKinematic(bool value)
{
    promoteStaticToKinematic = value;
}

// FUNCTION: 0x00821080
Physics::PhysicsActor *Physics::PhysicsScene::CreateActor(RigidBodyPrototype *prototype)
{
    PhysicsActor *actor = new PhysicsActor(0, (int)nxScene->userData);
    actor->Create(prototype, 0, 0, 1);
    return actor;
}

// FUNCTION: 0x00821120
bool Physics::PhysicsScene::RaycastAnySegment(const float *origin, const float *end, unsigned int hitMask, bool flag)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    __declspec(align(16)) float d[4];
    __m128 a = *(__m128 *)origin;
    *(__m128 *)d = _mm_sub_ps(*(__m128 *)end, a);
    float sq = (d[0] * d[0] + d[1] * d[1]) + d[2] * d[2];
    float s = sqrtf(sq);
    if (s <= 1e-6f)
    {
        return false;
    }
    float unit[4];
    NxRay nxray(ToNxVec3(origin), ToNxVec3((const float *)::Vector3::DivideScalar(unit, d, s)));
    unsigned int hit[4];
    hit[0] = hitMask;
    hit[1] = 0;
    hit[2] = 0;
    hit[3] = 0;
    NxGroupsMask &mask = *(NxGroupsMask *)hit;
    if (flag)
        return nxScene->raycastAnyBounds(nxray, NX_ALL_SHAPES, -1, s, &mask);
    return nxScene->raycastAnyShape(nxray, NX_ALL_SHAPES, -1, s, &mask, 0);
}

// FUNCTION: 0x008212F0
bool Physics::PhysicsScene::RaycastAnyRay(const float *origin, const float *dir, unsigned int hitMask, bool flag)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    NxRay ray(ToNxVec3(origin), ToNxVec3(dir));
    NxGroupsMask mask;
    mask.bits0 = hitMask;
    mask.bits1 = 0;
    mask.bits2 = 0;
    mask.bits3 = 0;
    if (flag)
        return nxScene->raycastAnyBounds(ray, NX_ALL_SHAPES, 0xffffffff, NX_MAX_F32, &mask);
    return nxScene->raycastAnyShape(ray, NX_ALL_SHAPES, 0xffffffff, NX_MAX_F32, &mask, 0);
}

// FUNCTION: 0x00821410 Physics::IPhysicsScene::~IPhysicsScene

// FUNCTION: 0x00821420 Physics::IPhysicsScene::`scalar deleting destructor'

// FUNCTION: 0x00821440
void Physics::PhysicsScene::AddImpulseToAllActors(float *param_1, float *param_2)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int count = nxScene->getNbActors();
    NxActor **actors = nxScene->getActors();
    for (unsigned int i = 0; i < count; ++i)
    {
        actors[i]->addForceAtPos(ToNxVec3(param_1), ToNxVec3(param_2), NX_IMPULSE, true);
    }
}

// FUNCTION: 0x00821520
bool Physics::PhysicsScene::GroupsMaskEquals(const NxGroupsMask &a, const NxGroupsMask &b)
{
    if (a.bits0 == b.bits0 && a.bits1 == b.bits1 && a.bits2 == b.bits2 && a.bits3 == b.bits3)
    {
        return true;
    }
    return false;
}

namespace Physics
{
// The base's inline virtual, emitted with its vftable.
// FUNCTION: 0x00821570 NXU_userNotify::NXU_preNotifySceneInstance

// FUNCTION: 0x00821990 NxCapsuleControllerDesc::isValid

// FUNCTION: 0x008219F0 NxBoxControllerDesc::isValid

// FUNCTION: 0x00821A40
void PhysicsActorPairFiltering::onActorPairs(NxActorPairFilter *pairs, NxU32 count)
{
    static const unsigned short s_collidingGroups[3] = {4, 1, 6};
    if ((unsigned int)count <= 0)
        return;
    {
        int *p = (int *)pairs + 1;
        int n = count;
        do
        {
            NxActorGroup a = ((NxActor *)p[-1])->getGroup();
            NxActorGroup b = ((NxActor *)p[0])->getGroup();
            unsigned int i = 0;
            do
            {
                if (((a == s_collidingGroups[i]) || (b == s_collidingGroups[i])) && (a != 3) && (b != 3))
                    break;
                i = i + 1;
            } while (i < 3);
            if (i == 3)
                *((unsigned char *)p + 4) = 1;
            p += 3;
            n = n - 1;
        } while (n != 0);
    }
}

} // namespace Physics

// FUNCTION: 0x00821AD0
Physics::PhysicsTrigger *Physics::PhysicsScene::CreateTrigger(int a, int b)
{
    return new PhysicsTrigger((int)CreateActor((RigidBodyPrototype *)a));
}

// FUNCTION: 0x00821B40
Physics::IPhysicsController *Physics::PhysicsScene::CreateController(SCtrlDesc *desc)
{
    IPhysicsController *result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    switch (desc->GetType())
    {
    case 0: {
        SCtrlCapsuleDesc *cap = static_cast<SCtrlCapsuleDesc *>(desc);
        ControllerHitReportBlock *hit = new ControllerHitReportBlock;
        NxCapsuleControllerDesc cd;
        NxExtendedVec3 pos;
        memcpy(&cd.position, ToNxExtendedVec3(&pos.x, &cap->position.x), sizeof(NxExtendedVec3));
        cd.upDirection = ToNxControllerUpAxis(&cap->upAxis);
        cd.slopeLimit = cap->slope;
        cd.stepOffset = cap->step;
        cd.skinWidth = cap->skin;
        cd.callback = &hit->report;
        cd.radius = cap->radius;
        cd.height = cap->height;
        cd.userData = hit;
        ::NxController *sh = controllerManager->createController(nxScene, cd);
        return new PhysicsControllerCapsule(this, reinterpret_cast<IPhysicsControllerShape *>(sh));
    }
    case 1: {
        struct BoxDescView : public SCtrlDesc
        {
            Math::Vector4f extents;
        };
        BoxDescView *box = static_cast<BoxDescView *>(desc);
        ControllerHitReportBlock *hit = new ControllerHitReportBlock;
        NxBoxControllerDesc bd;
        NxExtendedVec3 pos;
        memcpy(&bd.position, ToNxExtendedVec3(&pos.x, &box->position.x), sizeof(NxExtendedVec3));
        bd.upDirection = ToNxControllerUpAxis(&box->upAxis);
        bd.slopeLimit = box->slope;
        bd.stepOffset = box->step;
        bd.skinWidth = box->skin;
        bd.extents = ToNxVec3(&box->extents.x);
        bd.callback = &hit->report;
        bd.userData = hit;
        ::NxController *sh = controllerManager->createController(nxScene, bd);
        return new PhysicsControllerBox(this, sh);
    }
    }
    return result;
}

// FUNCTION: 0x00821F10
bool Physics::RaycastReportClosest::onHit(const NxRaycastHit &hit)
{
    if (!(hit.distance < maxDistance))
        return true;
    if (!(hit.distance < closestDistance))
        return true;
    if ((hit.shape->getGroupsMask().bits0 & includeMask) && !(hit.shape->getGroupsMask().bits0 & excludeMask) &&
        hit.shape->userData)
    {
        closestDistance = hit.distance;
        NxActor *actor = &hit.shape->getActor();
        hitOwner = GetActorOwner(actor);
        if (hitOwner)
        {
            result->physicsActor = (int)hitOwner;
            ISimulatable *v = hitOwner->GetOwnerSimulatable();
            Math::CollisionOutputParameter *rec = result;
            rec->writtenFields |= 8;
            rec->ownerSimulatable = v;
        }
        SetHitPoint(result, ToNxVec3(hit.worldImpact));
        SetHitNormal(result, ToNxVec3(hit.worldNormal));
        Math::CollisionOutputParameter *rec;
        unsigned cv = hit.shape->getGroupsMask().bits0;
        rec = result;
        rec->writtenFields |= 4;
        rec->collisionMask = cv;
        unsigned id = GetActorObjectId(actor);
        rec = result;
        rec->writtenFields |= 16;
        rec->objectId = id;
        result->roomId = GetActorRoomId(actor);
        result->soundMaterial = GetActorSoundMaterial(actor);
    }
    return true;
}

// FUNCTION: 0x00822070
Physics::RaycastReportAll::RaycastReportAll(void *hits, float distance, unsigned include, unsigned exclude,
                                            const NxRay *segmentRay, bool edgeAngle)
{
    maxDistance = distance;
    results = static_cast<std::vector<Math::CollisionOutputParameter> *>(hits);
    includeMask = include;
    excludeMask = exclude;
    hitOwner = 0;
    ray.orig = segmentRay->orig;
    ray.dir = segmentRay->dir;
    computeEdgeAngle = edgeAngle;
}

// FUNCTION: 0x008220D0
float Physics::RaycastReportAll::AngleToSphereEdgeDegrees(const Math::Vector4f *start, const Math::Vector4f *end,
                                                          const Math::Vector4f *point, float distance)
{
    Math::Vector4f dir;
    const __m128 &vs = *(const __m128 *)start;
    _mm_store_ps(&dir.x, _mm_sub_ps(_mm_load_ps(&end->x), vs));
    double den = (double)dir.x * dir.x + (double)dir.y * dir.y + (double)dir.z * (double)dir.z;
    double num = (point->y - start->y) * dir.y + (point->x - start->x) * dir.x + (point->z - start->z) * dir.z;
    float t = (float)(num / den);
    Math::Vector4f v;
    v.x = t * dir.x;
    v.y = t * dir.y;
    v.z = t * dir.z;
    *(__m128 *)&v = _mm_sub_ps(_mm_add_ps(vs, *(__m128 *)&v), *(const __m128 *)point);
    Math::Vector4f n;
    Vector3 *nn = Vector3::Normalized((Vector3 *)&n, (const Vector3 *)&v);
    __m128 pv = _mm_load_ps(&point->x);
    v.x = nn->x * distance;
    v.y = nn->y * distance;
    v.z = nn->z * distance;
    *(__m128 *)&v = _mm_sub_ps(_mm_add_ps(pv, *(__m128 *)&v), *(const __m128 *)start);
    Vector3 *nd2 = Vector3::Normalized((Vector3 *)&n, (const Vector3 *)&dir);
    return Vector3::AngleBetweenUnitDegrees(Vector3::Normalized((Vector3 *)&dir, (const Vector3 *)&v), nd2);
}

// FUNCTION: 0x008221F0 NxUserRaycastReport::`scalar deleting destructor'

// FUNCTION: 0x00822210
bool Physics::PhysicsScene::RaycastActor(RaycastResult *out, void *object, const float *originPtr, const float *dirPtr,
                                         unsigned mask)
{
    const AlignedVec3 &origin = *(const AlignedVec3 *)originPtr;
    const AlignedVec3 &dir = *(const AlignedVec3 *)dirPtr;
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    if (object)
    {
        PhysicsActor *actorObject = (PhysicsActor *)object;
        unsigned index = 0;
        while (actorObject->GetNxActor(index))
        {
            NxActor *actor = actorObject->GetNxActor(index);
            unsigned count = actor->getNbShapes();
            NxShape *const *shapes = actor->getShapes();
            float best = 3.4028234663852886e+38f;
            bool found = false;
            NxRay ray(ToNxVec3(&origin.x), ToNxVec3(&dir.x));
            for (unsigned i = 0; i < count; ++i)
            {
                NxGroupsMask shapeMask = shapes[i]->getGroupsMask();
                if ((shapeMask.bits0 & mask) != mask)
                {
                    NxRaycastHit hit;
                    if (shapes[i]->raycast(ray, 10000.0f, 0x12, hit, true))
                    {
                        found = true;
                        if (hit.distance < best)
                        {
                            best = hit.distance;
                            SetHitPoint(out, ToNxVec3(hit.worldImpact));
                            SetHitNormal(out, ToNxVec3(hit.worldNormal));
                            unsigned group = shapes[i]->getGroupsMask().bits0;
                            out->writtenFields |= 4;
                            out->collisionMask = group;
                            ISimulatable *simulatable = actorObject->GetOwnerSimulatable();
                            out->writtenFields |= 8;
                            out->ownerSimulatable = simulatable;
                            unsigned id = GetActorObjectId(actor);
                            out->writtenFields |= 0x10;
                            out->objectId = id;
                            out->roomId = GetActorRoomId(actor);
                            out->soundMaterial = GetActorSoundMaterial(actor);
                        }
                    }
                }
            }
            if (found)
                return true;
            ++index;
        }
    }
    return false;
}

template <class T> static inline void AssignTriggerHandler(T &report, void *handler)
{
    report.SetHandler(handler);
}

// FUNCTION: 0x008224F0
void Physics::PhysicsScene::SetTriggerReport(int value)
{
    mutex.Lock(-1);
    PhysicsManager::Get()->Lock(true);
    // the handler at +4, through the folded dword setter (0x00837BF0)
    AssignTriggerHandler(triggerReport, (void *)value);
    PhysicsManager::Get()->Unlock();
    mutex.Unlock();
}

// FUNCTION: 0x00822540
void Physics::PhysicsScene::AddRadialImpulse(const float *position, float magnitude, float radius)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    NxVec3 center = ToNxVec3(position);
    NxSphere sphere(center, radius);
    static NxShape **s_shapeBuffer = new NxShape *[200];
    unsigned count = nxScene->overlapSphereShapes(sphere, NX_ALL_SHAPES, 200, s_shapeBuffer, 0);
    for (unsigned i = 0; i < count; ++i)
    {
        NxShape *shape = s_shapeBuffer[i];
        if (shape->getActor().isDynamic() && !shape->getActor().readBodyFlag(NX_BF_KINEMATIC))
        {
            NxVec3 p = shape->getGlobalPosition();
            NxVec3 force = p - center;
            force.normalize();
            force = force * magnitude;
            shape->getActor().addForceAtPos(force, center, NX_IMPULSE, true);
        }
    }
}

#define DEFINE_VSP_AT(T)                                                                                               \
    template <> void *ECBase::ECDynArray<T *>::At(unsigned int n)                                                      \
    {                                                                                                                  \
        if (n < this->size())                                                                                          \
            return &std::vector<T *>::operator[](n);                                                                   \
        return &ECBase::ECDynArray<T *>::s_default;                                                                    \
    }

// FUNCTION: 0x008227D0
DEFINE_VSP_AT(Physics::PhysicsNxActorVariableSet<NxMat34>)

// FUNCTION: 0x00822800
DEFINE_VSP_AT(Physics::PhysicsNxActorVariableSet<NxQuat>)

// FUNCTION: 0x00822830
DEFINE_VSP_AT(Physics::PhysicsNxActorVariableSet<NxVec3>)

// FUNCTION: 0x00822860
DEFINE_VSP_AT(Physics::PhysicsNxClothVariableSet<float>)
#undef DEFINE_VSP_AT

// FUNCTION: 0x00822B10
void Physics::PhysicsScene::LoadEnvStatPhys(Gff4::StructReader *in)
{
    if (g_ClientOptions->debugOptions.useOptimizedPhysics.Get())
    {
        struct ListRef
        {
            char *a;
            int b;
            int c;
            int d;
            __forceinline void GetData(int &out) const
            {
                if (a != 0 && b != -1)
                    out = (int)a + b + 4;
            }
        } ref;
        Gff4::Field *f1 = in->GetTemplateView(&ref)->FindFieldById(0xc26);
        if (f1 != 0)
        {
            Gff4::StructReader local20 = in->GetStructField(f1);
            Gff4::Field *f2 = local20.GetTemplateView(&ref)->FindFieldById(0xea0);
            if (f2 != 0)
            {
                Gff4::StructReader local10 = local20.GetStructField(f2);
                int iVar4 = 0;
                local10.GetListReaderById(&ref, 0xea1);
                ref.GetData(iVar4);
                this->LoadStaticPhysics((void *)iVar4, false);
            }
        }
    }
}

// FUNCTION: 0x00822E20
void Physics::PhysicsScene::FetchResults()
{
    if (nxScene != 0 && simulationEnabled && resultsPending)
    {
        nxScene->fetchResults(NX_RIGID_BODY_FINISHED, true, 0);
        NxReal maxTimestep;
        NxU32 maxIterations;
        NxTimeStepMethod method;
        NxU32 substeps;
        nxScene->getTiming(maxTimestep, maxIterations, method, &substeps);
        if (substeps != 0)
        {
            controllerManager->updateControllers();
            DefaultSet<PhysicsActor *>::Iterator it;
            for (dynamicActors.Begin(it); it.second; dynamicActors.Next(it))
            {
                PhysicsActor *const &actor = it.second ? *it.first : *dynamicActors.defaultValue;
                ISimulatableNode *node = static_cast<ISimulatableNode *>(actor->GetUnk1C());
                if (node != 0)
                {
                    node->MarkPhysicsMoved();
                }
            }
            for (unsigned int i = 0; i < nxScene->getNbCloths(); ++i)
            {
                NxCloth *cloth = nxScene->getCloths()[i];
                if (cloth)
                {
                    PhysicsCloth *owner = static_cast<PhysicsCloth *>(cloth->userData);
                    if (owner)
                    {
                        ISimulatableNode *node = reinterpret_cast<ISimulatableNode *>(owner->simulatableNode);
                        if (node)
                            node->Update();
                    }
                }
            }
        }
        PhysicsManager::Get()->Unlock();
        mutex.Unlock();
    }
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    resultsPending = false;
}

// FUNCTION: 0x008230E0 ECBase::ECDynArray<NxSweepQueryHit>::GetRange
template void ECBase::ECDynArray<NxSweepQueryHit>::GetRange(NxSweepQueryHit **first, NxSweepQueryHit **last);

// FUNCTION: 0x00823190
template <>
DefaultSet<Physics::PhysicsActor *>::Iterator DefaultSet<Physics::PhysicsActor *>::Find(
    Physics::PhysicsActor *const &key)
{
    Iterator result;
    result.first = set.find(key);
    if (result.first != set.end())
        result.second = true;
    return result;
}

// FUNCTION: 0x008232A0
// The prototype under the key, if any, erased from the table and deleted.
void __fastcall Physics::EraseAndDeleteMaterialRecord(ECBase::ECHashMap<unsigned int, MaterialPrototype *> *table,
                                                      const unsigned int *unused, const unsigned int &key)
{
    if (!table->empty())
    {
        ECBase::ECHashMap<unsigned int, MaterialPrototype *>::iterator it = table->lower_bound(key);
        if (it != table->end())
        {
            MaterialPrototype *prototype = it->second;
            table->erase(it);
            delete prototype;
        }
    }
}

// FUNCTION: 0x00823330
template <> inline Physics::PhysicsScene::PhysicsEntityReport<unsigned int>::~PhysicsEntityReport()
{
}

#define DEFINE_VSP_RELEASE(T)                                                                                          \
    template <> void VariableSetPool<T>::Release(T **item)                                                             \
    {                                                                                                                  \
        Multithreading::ScopedLock lock(&mutex, false);                                                                \
        lock.Lock(-1);                                                                                                 \
        unsigned int index = items.IndexOf(*item);                                                                     \
        if (index == 0xffffffff)                                                                                       \
            return;                                                                                                    \
        if (index >= count)                                                                                            \
            return;                                                                                                    \
        (*item)->~T();                                                                                                 \
        --count;                                                                                                       \
        items[index] = items[count];                                                                                   \
        items[count] = *item;                                                                                          \
        *item = 0;                                                                                                     \
    }

#define DEFINE_VSP_RELEASE_ALL(T)                                                                                      \
    template <> void VariableSetPool<T>::ReleaseAll()                                                                  \
    {                                                                                                                  \
        unsigned int i = 0;                                                                                            \
        if (count > 0)                                                                                                 \
        {                                                                                                              \
            do                                                                                                         \
            {                                                                                                          \
                T **item = i < items.InlineSize() ? items.RawFirst() + i : &ECBase::ECDynArray<T *>::s_default;        \
                Release(item);                                                                                         \
                ++i;                                                                                                   \
            } while (i < count);                                                                                       \
        }                                                                                                              \
        count = 0;                                                                                                     \
    }

namespace Physics
{
// FUNCTION: 0x00823460
DEFINE_VSP_RELEASE(PhysicsNxActorVariableSet<NxMat34>)

// FUNCTION: 0x00823580
DEFINE_VSP_RELEASE(PhysicsNxActorVariableSet<NxQuat>)

// FUNCTION: 0x008236A0
DEFINE_VSP_RELEASE(PhysicsNxActorVariableSet<NxVec3>)

// FUNCTION: 0x008237C0
DEFINE_VSP_RELEASE(PhysicsNxActorVariableSet_Unknown16)

// FUNCTION: 0x008238E0
DEFINE_VSP_RELEASE(PhysicsNxClothVariableSet<float>)

// FUNCTION: 0x00823B90
DEFINE_VSP_RELEASE_ALL(PhysicsNxActorVariableSet<NxMat34>)

// FUNCTION: 0x00823BE0
DEFINE_VSP_RELEASE_ALL(PhysicsNxActorVariableSet<NxQuat>)

// FUNCTION: 0x00823C30
DEFINE_VSP_RELEASE_ALL(PhysicsNxActorVariableSet<NxVec3>)

// FUNCTION: 0x00823C80
DEFINE_VSP_RELEASE_ALL(PhysicsNxActorVariableSet_Unknown16)

// FUNCTION: 0x00823CD0
DEFINE_VSP_RELEASE_ALL(PhysicsNxClothVariableSet<float>)
} // namespace Physics
#undef DEFINE_VSP_RELEASE
#undef DEFINE_VSP_RELEASE_ALL

template <> void ECBase::ECDynArray<NxActor *>::RemoveValue(NxActor *const &value)
{
    int index = this->IndexOf(value);
    if (index != -1)
    {
        this->erase(this->begin() + index);
    }
}

template <> void ECBase::ECDynArray<NxTriangleMesh *>::RemoveValue(NxTriangleMesh *const &value)
{
    int index = this->IndexOf(value);
    if (index != -1)
    {
        this->erase(this->begin() + index);
    }
}

// FUNCTION: 0x00823D20
void Physics::PhysicsScene::ReleaseNxActor(NxActor *nxActor)
{
    NxActor *actor = nxActor;
    if (actor != 0)
    {
        loadedActors.RemoveValue(nxActor);
        unsigned int count = actor->getNbShapes();
        NxShape *const *shapes = actor->getShapes();
        unsigned int i = 0;
        if (count > 0)
        {
            do
            {
                DestroyShapeUserRecord(shapes[i]);
                i = i + 1;
            } while (i < count);
        }
        DestroyActorUserRecord(actor);
        nxScene->releaseActor(*actor);
    }
}

// FUNCTION: 0x00823DA0
void Physics::PhysicsScene::ReleaseSdkResource(NxTriangleMesh *triangleMesh)
{
    NxTriangleMesh *mesh = triangleMesh;
    if (mesh != 0)
    {
        loadedMeshes.RemoveValue(triangleMesh);
        nxScene->getPhysicsSDK().releaseTriangleMesh(*mesh);
    }
}

// From src/Physics/0x00823DE0_Physics_PhysicsScene_ReleaseVariableSet.cpp
// FUNCTION: 0x00823DE0
void Physics::PhysicsScene::ReleaseVariableSet(IPhysicsVariableSet *variableSet)
{
    IPhysicsVariableSet *set = *(IPhysicsVariableSet *volatile *)&variableSet;
    if (set->IsActorPoseSet())
    {
        variableSet = set;
        s_nxMat34VariableSetPool.Release(reinterpret_cast<PhysicsNxActorVariableSet<NxMat34> **>(&variableSet));
        return;
    }
    if (set->IsActorOrientationSet())
    {
        variableSet = set;
        s_nxQuatVariableSetPool.Release(reinterpret_cast<PhysicsNxActorVariableSet<NxQuat> **>(&variableSet));
        return;
    }
    if (set->IsActorPositionSet())
    {
        variableSet = set;
        s_nxVec3VariableSetPool.Release(reinterpret_cast<PhysicsNxActorVariableSet<NxVec3> **>(&variableSet));
        return;
    }
    if (set->vf24())
    {
        variableSet = set;
        s_nxUnknown16VariableSetPool.Release(reinterpret_cast<PhysicsNxActorVariableSet_Unknown16 **>(&variableSet));
        return;
    }
    if (set->IsClothFloatSet())
    {
        variableSet = set;
        s_nxClothFloatVariableSetPool.Release(reinterpret_cast<PhysicsNxClothVariableSet<float> **>(&variableSet));
    }
}

// FUNCTION: 0x00823EA0
template <> inline Physics::PhysicsScene::PhysicsEntityReport<NxShape *>::~PhysicsEntityReport()
{
}

#define DEFINE_VSP_DTOR(T)                                                                                             \
    template <> Physics::VariableSetPool<T>::~VariableSetPool()                                                        \
    {                                                                                                                  \
        ReleaseAll();                                                                                                  \
        for (unsigned int i = 0; i < blocks.size(); ++i)                                                               \
        {                                                                                                              \
            ::operator delete(blocks[i]);                                                                              \
        }                                                                                                              \
    }

// FUNCTION: 0x008240A0
DEFINE_VSP_DTOR(Physics::PhysicsNxActorVariableSet<NxMat34>)

// FUNCTION: 0x00824150
DEFINE_VSP_DTOR(Physics::PhysicsNxActorVariableSet<NxQuat>)

// FUNCTION: 0x00824200
DEFINE_VSP_DTOR(Physics::PhysicsNxActorVariableSet<NxVec3>)

// FUNCTION: 0x008242B0
DEFINE_VSP_DTOR(Physics::PhysicsNxActorVariableSet_Unknown16)

// FUNCTION: 0x00824360
DEFINE_VSP_DTOR(Physics::PhysicsNxClothVariableSet<float>)
#undef DEFINE_VSP_DTOR

// The record arrays use out-of-line destructors that tail-call the vectors'
// cleanup.
// FUNCTION: 0x00824410 std::vector<Physics::ActorUserRecord>::_Tidy
// FUNCTION: 0x00824460 std::vector<Physics::ShapeUserRecord>::_Tidy
template <> inline __declspec(noinline) ECBase::ECDynArray<Physics::ActorUserRecord>::~ECDynArray()
{
}

// FUNCTION: 0x008245E0
void Physics::PhysicsScene::ReleaseStaticActors()
{
    while (!loadedActors.empty())
    {
        ReleaseNxActor(loadedActors[loadedActors.size() - 1]);
    }
}

// FUNCTION: 0x00824650
void Physics::PhysicsScene::ReleaseStaticSecondaryObjects()
{
    while (!loadedMeshes.empty())
    {
        ReleaseSdkResource(loadedMeshes[loadedMeshes.size() - 1]);
    }
}

// FUNCTION: 0x008246C0
void Physics::PhysicsScene::RemoveVariableSetsOfActor(NxActor *nxActor)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    for (int index = variableSets.InlineSize() - 1; index >= 0; --index)
    {
        IPhysicsVariableSet *variableSet = variableSets[index];
        if (variableSet->IsActorVariableSet() && variableSet->GetNxActor() == nxActor)
        {
            ReleaseVariableSet(variableSet);
            variableSets.RemoveAt(index);
        }
    }
}

// FUNCTION: 0x008247B0
void Physics::PhysicsScene::RemoveVariableSetsOfCloth(NxCloth *nxCloth)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    for (int index = variableSets.InlineSize() - 1; index >= 0; --index)
    {
        IPhysicsVariableSet *variableSet = variableSets[index];
        if (variableSet->IsClothVariableSet() && variableSet->GetNxCloth() == nxCloth)
        {
            ReleaseVariableSet(variableSet);
            variableSets.RemoveAt(index);
        }
    }
}

// FUNCTION: 0x008248A0
void Physics::PhysicsScene::PopFilterOps()
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    if (!filterOps.empty())
    {
        filterOps.pop_back();
        FilterOps &mode = filterOps.back();
        NxFilterOp e1 = (NxFilterOp)ToNxEnum(&mode.op0);
        NxFilterOp e2 = (NxFilterOp)ToNxEnum(&mode.op1);
        NxFilterOp e3 = (NxFilterOp)ToNxEnum(&mode.op2);
        mutex.Lock(-1);
        PhysicsManager::Get()->Lock(true);
        nxScene->lockQueries();
        NxFilterOp o1, o2, o3;
        nxScene->getFilterOps(o1, o2, o3);
        if (e1 != o1 || e2 != o2 || e3 != o3)
        {
            nxScene->setFilterOps(e1, e2, e3);
        }
        nxScene->unlockQueries();
        PhysicsManager::Get()->Unlock();
        mutex.Unlock();
    }
}

// FUNCTION: 0x00824B30
template <> DefaultSet<Physics::PhysicsActor *>::Iterator DefaultSet<Physics::PhysicsActor *>::Erase(Iterator &it)
{
    Iterator next;
    if (it.second)
    {
        it.second = false;
        next.first = set.erase(reinterpret_cast<Set::iterator &>(it.first));
        if (next.first != set.end())
            next.second = true;
    }
    return next;
}

// FUNCTION: 0x00825CA0
void Physics::PhysicsScene::RemoveDynamicActor(PhysicsActor *actor)
{
    DefaultSet<PhysicsActor *>::Iterator it = dynamicActors.Find(actor);
    dynamicActors.Erase(it);
}

// FUNCTION: 0x00825CE0
template <> inline Physics::PhysicsScene::PhysicsEntityReport<NxSweepQueryHit>::~PhysicsEntityReport()
{
}

// FUNCTION: 0x00825E90 ECBase::ECDynArray<Physics::Contact>::ReserveContactVector
// Grows the contact vector's storage to n when n is above its size.
template void ECBase::ECDynArray<Physics::Contact>::ReserveContactVector(unsigned int n);

// FUNCTION: 0x00826740
Physics::UserDataEncoder::~UserDataEncoder()
{
    while (encodedProperties.size() != 0)
    {
        unsigned int index = encodedProperties.size() - 1;
        delete[] const_cast<char *>(*encodedProperties.GetOrDefault(index));
        encodedProperties.RemoveAt(encodedProperties.size() - 1);
    }
    if (properties != 0)
    {
        ::operator delete(properties);
        properties = 0;
    }
}

// FUNCTION: 0x008268C0 ECBase::ECDynArray<Physics::Contact>::ECDynArray
template ECBase::ECDynArray<Physics::Contact>::ECDynArray(const ECDynArray &);

// FUNCTION: 0x00826920 ECBase::ECDynArray<Physics::Contact>::operator=
template ECBase::ECDynArray<Physics::Contact> &ECBase::ECDynArray<Physics::Contact>::operator=(const ECDynArray &);

// FUNCTION: 0x00826CB0
void Physics::PhysicsScene::AddDynamicActor(PhysicsActor *actor)
{
    dynamicActors.Insert(&actor);
}

// FUNCTION: 0x00826CD0
void Physics::PhysicsScene::GetContacts(void *filter, void *out)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    mutex.Lock(-1);
    PhysicsManager::Get()->Lock(true);
    ECBase::ECDynArray<Contact> v(contactReport.contacts);
    static_cast<ECBase::ECDynArray<Contact> *>(out)->ReserveContactVector(v.InlineSize());
    if (filter == 0)
    {
        *static_cast<ECBase::ECDynArray<Contact> *>(out) = v;
    }
    else
    {
        for (int i = v.InlineSize() - 1; i >= 0; --i)
        {
            if (v[i].ownerA == filter || v[i].ownerB == filter)
            {
                static_cast<ECBase::ECDynArray<Contact> *>(out)->push_back(v[i]);
            }
        }
    }
    PhysicsManager::Get()->Unlock();
    mutex.Unlock();
}

// FUNCTION: 0x00826E60
void Physics::PhysicsScene::GetFilteredContacts(void *out)
{
    Multithreading::Mutex *m = &mutex;
    Multithreading::ScopedLock lock(m, false);
    lock.Lock(-1);
    m->Lock(-1);
    PhysicsManager::Get()->Lock(true);
    ECBase::ECDynArray<Contact> v(contactReport.contacts);
    static_cast<ECBase::ECDynArray<Contact> *>(out)->ReserveContactVector(v.InlineSize());
    for (int i = v.InlineSize() - 1; i >= 0; --i)
    {
        if ((v[i].ownerA && static_cast<PhysicsActor *>(v[i].ownerA)->ReturnsFalse()) ||
            (v[i].ownerB && static_cast<PhysicsActor *>(v[i].ownerB)->ReturnsFalse()))
        {
            static_cast<ECBase::ECDynArray<Contact> *>(out)->push_back(v[i]);
        }
    }
    PhysicsManager::Get()->Unlock();
    m->Unlock();
}

// Emitted by VC8 with the vftable.
// FUNCTION: 0x00827030 Physics::UserDataEncoder::`scalar deleting destructor'

// The material table's insert, called by its operator[] (0x0082BC80).
// FUNCTION: 0x00827140 stdext::_Hash::insert

// FUNCTION: 0x00827690
template <>
Physics::PhysicsScene::PhysicsEntityReport<NxShape *>::PhysicsEntityReport(const std::vector<unsigned int> *ignoredIds)
    : entities(0)
{
    this->ignoredIds = ignoredIds;
}

// FUNCTION: 0x008276B0
template <> bool Physics::PhysicsScene::PhysicsEntityReport<NxShape *>::onEvent(unsigned int count, NxShape **items)
{
    for (unsigned int i = 0; i < count; ++i)
    {
        bool found = false;
        if (ignoredIds)
        {
            unsigned int id = GetObjectId(items[i]);
            for (std::vector<unsigned int>::const_iterator it = ignoredIds->begin(); it != ignoredIds->end(); ++it)
            {
                if (id == *it)
                    found = true;
            }
        }
        if (!found)
            entities.push_back(items[i]);
    }
    return true;
}

// FUNCTION: 0x008277D0
template <> void ECBase::ECDynArray<NxSweepQueryHit>::Clear(bool release)
{
    if (release)
    {
        this->clear();
        std::vector<NxSweepQueryHit>().swap(*this);
    }
    else if (this->InlineSize() != 0)
    {
        ECBase::ECDynArrayResize(*this, 0, static_cast<const NxSweepQueryHit *>(0));
    }
}

// FUNCTION: 0x008278C0
template <>
Physics::PhysicsScene::PhysicsEntityReport<NxSweepQueryHit>::PhysicsEntityReport(
    const std::vector<unsigned int> *ignoredIds)
    : entities(0)
{
    this->ignoredIds = ignoredIds;
}

// FUNCTION: 0x008278E0
template <>
bool Physics::PhysicsScene::PhysicsEntityReport<NxSweepQueryHit>::onEvent(unsigned int count, NxSweepQueryHit *hits)
{
    for (unsigned int i = 0; i < count; ++i)
    {
        bool found = false;
        if (ignoredIds)
        {
            unsigned int id = GetObjectId(hits[i]);
            for (std::vector<unsigned int>::const_iterator it = ignoredIds->begin(); it != ignoredIds->end(); ++it)
            {
                if (id == *it)
                    found = true;
            }
        }
        if (!found)
            entities.push_back(hits[i]);
    }
    return true;
}

// FUNCTION: 0x00827A10
template <>
Physics::PhysicsScene::PhysicsEntityReport<unsigned int>::PhysicsEntityReport(
    const std::vector<unsigned int> *ignoredIds)
    : entities(0)
{
    this->ignoredIds = ignoredIds;
}

static __forceinline void SetHitNormal(Math::CollisionOutputParameter &out, const Vector3f &v)
{
    out.normal.x = v.x;
    out.normal.y = v.y;
    out.normal.z = v.z;
    out.writtenFields |= 2;
}

static __forceinline void SetHitPoint(Math::CollisionOutputParameter &out, const Vector3f &v)
{
    out.writtenFields |= 1;
    out.point.x = v.x;
    out.point.y = v.y;
    out.point.z = v.z;
}

// FUNCTION: 0x00827B70
template <> inline __declspec(noinline) ECBase::ECDynArray<Physics::ActorUserRecord>::ECDynArray(unsigned int count)
{
    if (count > 0)
    {
        this->resize(count);
    }
}

// FUNCTION: 0x00827BE0
template <> inline __declspec(noinline) ECBase::ECDynArray<Physics::ShapeUserRecord>::ECDynArray(unsigned int count)
{
    if (count > 0)
    {
        this->resize(count);
    }
}

#define DEFINE_VSP_GROW(T)                                                                                             \
    template <> bool VariableSetPool<T>::Grow(unsigned int count)                                                      \
    {                                                                                                                  \
        unsigned int n = count;                                                                                        \
        if (count <= 1)                                                                                                \
        {                                                                                                              \
            n = 1;                                                                                                     \
        }                                                                                                              \
        T *p = static_cast<T *>(::operator new(n * sizeof(T)));                                                        \
        if (p == 0)                                                                                                    \
        {                                                                                                              \
            return false;                                                                                              \
        }                                                                                                              \
        blocks.push_back(p);                                                                                           \
        unsigned int used = items.InlineSize();                                                                        \
        items.resize(used + n);                                                                                        \
        for (unsigned int i = 0; i < n; ++i)                                                                           \
        {                                                                                                              \
            items[used + i] = &p[i];                                                                                   \
        }                                                                                                              \
        return true;                                                                                                   \
    }

#define DEFINE_VSP_ALLOC(T)                                                                                            \
    template <> T *VariableSetPool<T>::Allocate()                                                                      \
    {                                                                                                                  \
        T *result = 0;                                                                                                 \
        Multithreading::ScopedLock lock(&mutex, false);                                                                \
        if (lock.Lock(-1))                                                                                             \
        {                                                                                                              \
            unsigned int size = items.InlineSize();                                                                    \
            unsigned int idx = count;                                                                                  \
            if (idx < size)                                                                                            \
            {                                                                                                          \
                count = idx + 1;                                                                                       \
                result = items[idx];                                                                                   \
            }                                                                                                          \
            else                                                                                                       \
            {                                                                                                          \
                if (size <= 1)                                                                                         \
                {                                                                                                      \
                    size = 1;                                                                                          \
                }                                                                                                      \
                if (Grow(size))                                                                                        \
                {                                                                                                      \
                    idx = count;                                                                                       \
                    count = idx + 1;                                                                                   \
                    result = *static_cast<T **>(items.At(idx));                                                        \
                }                                                                                                      \
            }                                                                                                          \
            lock.Unlock();                                                                                             \
        }                                                                                                              \
        return result;                                                                                                 \
    }

namespace Physics
{
// FUNCTION: 0x00827C50
DEFINE_VSP_GROW(PhysicsNxActorVariableSet<NxMat34>)

// FUNCTION: 0x00827D10
DEFINE_VSP_ALLOC(PhysicsNxActorVariableSet<NxMat34>)

// FUNCTION: 0x00827E00
DEFINE_VSP_GROW(PhysicsNxActorVariableSet<NxQuat>)

// FUNCTION: 0x00827EC0
DEFINE_VSP_ALLOC(PhysicsNxActorVariableSet<NxQuat>)

// FUNCTION: 0x00827FB0
DEFINE_VSP_GROW(PhysicsNxActorVariableSet<NxVec3>)

// FUNCTION: 0x00828060
DEFINE_VSP_ALLOC(PhysicsNxActorVariableSet<NxVec3>)

// FUNCTION: 0x00828150
DEFINE_VSP_GROW(PhysicsNxActorVariableSet_Unknown16)

// FUNCTION: 0x00828200
DEFINE_VSP_GROW(PhysicsNxClothVariableSet<float>)

// FUNCTION: 0x008282B0
DEFINE_VSP_ALLOC(PhysicsNxClothVariableSet<float>)
} // namespace Physics
#undef DEFINE_VSP_GROW
#undef DEFINE_VSP_ALLOC

// FUNCTION: 0x008283A0
void Physics::PhysicsScene::RecordLoadedActor(NxActor *actor)
{
    if (actor != 0)
    {
        if (loadedActors.IndexOf(actor) == -1)
        {
            loadedActors.push_back(actor);
        }
    }
}

// FUNCTION: 0x008283D0
void Physics::PhysicsScene::RecordLoadedTriangleMesh(NxTriangleMesh *mesh)
{
    if (mesh != 0)
    {
        if (loadedMeshes.IndexOf(mesh) == -1)
        {
            loadedMeshes.push_back(mesh);
        }
    }
}

// FUNCTION: 0x00828400
bool Physics::RaycastReportAll::onHit(const NxRaycastHit &hit)
{
    if (hit.distance < maxDistance && (hit.shape->getGroupsMask().bits0 & includeMask) &&
        !(hit.shape->getGroupsMask().bits0 & excludeMask) && hit.shape->userData)
    {
        Math::CollisionOutputParameter storage;
        Math::CollisionOutputParameter *record = &storage;
        NxActor *actor = &hit.shape->getActor();
        PhysicsActor *owner = GetActorOwner(actor);
        hitOwner = owner;
        if (owner)
        {
            record->physicsActor = reinterpret_cast<int>(owner);
            record->ownerSimulatable = owner->GetOwnerSimulatable();
            record->writtenFields = 8;
        }

        SetHitPoint(*record, ToNxVec3(hit.worldImpact));
        SetHitNormal(*record, ToNxVec3(hit.worldNormal));

        record->collisionMask = hit.shape->getGroupsMask().bits0;
        record->writtenFields |= 4;

        record->objectId = GetActorObjectId(actor);
        record->writtenFields |= 0x10;

        record->roomId = GetActorRoomId(actor);
        record->soundMaterial = GetActorSoundMaterial(actor);

        if (computeEdgeAngle)
        {
            switch (hit.shape->getType())
            {
            case NX_SHAPE_BOX: {
                const unsigned int adjacentCorners[24] = {1, 3, 7, 0, 2, 6, 1, 3, 5, 0, 2, 4,
                                                          3, 5, 7, 2, 4, 6, 1, 5, 7, 0, 4, 6};
                NxBoxShape *box = static_cast<NxBoxShape *>(hit.shape);
                NxVec3 dim = box->getDimensions();
                NxVec3 pos = box->getGlobalPosition();
                NxMat33 rot = box->getGlobalOrientation();

                // Local corners follow the adjacency table above.
                NxVec3 localCorners[8] = {NxVec3(dim.x, -dim.y, dim.z),   NxVec3(dim.x, -dim.y, -dim.z),
                                          NxVec3(dim.x, dim.y, -dim.z),   NxVec3(dim.x, dim.y, dim.z),
                                          NxVec3(-dim.x, dim.y, dim.z),   NxVec3(-dim.x, dim.y, -dim.z),
                                          NxVec3(-dim.x, -dim.y, -dim.z), NxVec3(-dim.x, -dim.y, dim.z)};
                NxVec3 corners[8];
                corners[0] = rot * localCorners[0] + pos;
                corners[1] = rot * localCorners[1] + pos;
                corners[2] = rot * localCorners[2] + pos;
                corners[3] = rot * localCorners[3] + pos;
                corners[4] = rot * localCorners[4] + pos;
                corners[5] = rot * localCorners[5] + pos;
                corners[6] = rot * localCorners[6] + pos;
                corners[7] = rot * localCorners[7] + pos;

                NxVec3 rayStart = ray.orig;
                NxVec3 rayEnd = ray.orig + ray.dir * maxDistance;
                NxVec3 rayDir = rayEnd - rayStart;
                rayDir.normalize();

                float t = ((pos.x - rayStart.x) * rayDir.x + (pos.y - rayStart.y) * rayDir.y +
                           (pos.z - rayStart.z) * rayDir.z) /
                          (rayDir.x * rayDir.x + rayDir.y * rayDir.y + rayDir.z * rayDir.z);
                NxVec3 projCenter = NxVec3(rayStart) + rayDir * t;
                NxVec3 perp = pos - projCenter;
                perp.normalize();

                // Score each corner by its projection along the ray and the side of the centerline it occupies.
                float dots[8];
                for (unsigned int i = 0; i < 8; ++i)
                {
                    NxVec3 rel = corners[i] - projCenter;
                    float sign = (rel.dot(perp) < 0.0f) ? -1.0f : 1.0f;
                    rel = corners[i] - rayStart;
                    struct __declspec(align(16)) AlignedNxVec3
                    {
                        NxVec3 v;
                    };
                    AlignedNxVec3 v1 = {Physics::ToNxVec3(&rel.x)};
                    struct Dot34
                    {
                        static __forceinline float call(const Vector3f &a, const NxVec3 &b)
                        {
                            return a.x * b.x + a.y * b.y + a.z * b.z;
                        }
                    };
                    dots[i] = Dot34::call(ToNxVec3(rayEnd - rayStart), v1.v) * sign;
                }

                float maxVal = 0.0f;
                float minVal = 0.0f;
                unsigned int maxIdx = 0;
                unsigned int minIdx = 0;
                for (unsigned int i = 0; i < 8; ++i)
                {
                    float d = dots[i];
                    if (d > maxVal)
                    {
                        maxVal = d;
                        maxIdx = i;
                    }
                    if (d < minVal)
                    {
                        minVal = d;
                        minIdx = i;
                    }
                }

                unsigned int bestIdx = (-minVal < maxVal) ? minIdx : maxIdx;

                NxVec3 bestCorner = corners[bestIdx];
                float bestAngle = 45.0f;

                // Test the three edges incident to the selected corner.
                Vector3f hitDirNorm = Vector3::Normalized(ToNxVec3(hit.worldImpact - rayStart));

                unsigned int startIdx = bestIdx * 3;
                unsigned int endIdx = startIdx + 3;
                for (unsigned int i = startIdx; i < endIdx; ++i)
                {
                    unsigned int cornerIdx = adjacentCorners[i];
                    NxVec3 other = corners[cornerIdx];
                    NxVec3 edge = other - bestCorner;
                    float u =
                        ((hit.worldImpact.x - bestCorner.x) * edge.x + (hit.worldImpact.y - bestCorner.y) * edge.y +
                         (hit.worldImpact.z - bestCorner.z) * edge.z) /
                        (edge.x * edge.x + edge.y * edge.y + edge.z * edge.z);
                    if (u >= 0.0f && u <= 1.0f)
                    {
                        NxVec3 edgePt = bestCorner + edge * u;
                        maxVal = Vector3::AngleBetweenUnitDegrees(&Vector3::Normalized(ToNxVec3(edgePt - rayStart)),
                                                                  &hitDirNorm);
                        if (maxVal < bestAngle)
                            bestAngle = maxVal;
                    }
                }

                record->f30 = bestAngle;
                record->writtenFields |= 0x40;
                break;
            }
            case NX_SHAPE_CAPSULE: {
                NxCapsuleShape *capsule = static_cast<NxCapsuleShape *>(hit.shape);
                Math::Vector4f rayStart;
                FromNxVec3Into(&rayStart, ray.orig);
                struct Vec4Ops
                {
                    static __forceinline Vector3f Sub(const Math::Vector4f &a, const Math::Vector4f &b)
                    {
                        return Vector3f(_mm_sub_ps(a.v, b.v));
                    }
                    static __forceinline Vector3f Add(const Vector3f &a, const Math::Vector4f &b)
                    {
                        return Vector3f(_mm_add_ps(a.simd, b.v));
                    }
                    static __forceinline Vector3f Seg(const Math::Vector4f &c, const NxVec3 &a)
                    {
                        Vector3f av(a.x, a.y, a.z);
                        return Vector3f(_mm_sub_ps(_mm_add_ps(c.v, av.simd), c.v));
                    }
                    static __forceinline Vector3f Scaled(const NxVec3 &a, const float &dist)
                    {
                        float dx = a.x;
                        float sc = dist;
                        return Vector3f(dx * sc, a.y * sc, a.z * sc);
                    }
                    static __forceinline void Assign(Math::Vector4f &dst, const Vector3f &src)
                    {
                        dst.v = src.simd;
                    }
                };
                Math::Vector4f rayEnd;
                FromNxVec3Into(&rayEnd, ray.orig + ray.dir * maxDistance);
                Vector3f rayDir = Vec4Ops::Sub(rayEnd, rayStart);
                Math::Vector4f center;
                FromNxVec3Into(&center, capsule->getGlobalPosition());

                NxVec3 worldAxis = capsule->getGlobalOrientation() * NxVec3(0.0f, 1.0f, 0.0f);
                struct __declspec(align(16)) AlignedNxVec3
                {
                    NxVec3 v;
                };
                AlignedNxVec3 axis = {Physics::ToNxVec3(&worldAxis.x)};
                float height = capsule->getHeight();
                float radius = capsule->getRadius();

                Math::Vector4f origin(rayStart);
                float t = ((center.x - origin.x) * rayDir.x + (center.y - origin.y) * rayDir.y +
                           (center.z - origin.z) * rayDir.z) /
                          (rayDir.x * rayDir.x + rayDir.y * rayDir.y + rayDir.z * rayDir.z);
                Vector3f closestOnRay = Vec4Ops::Add(Vector3f(rayDir) * t, rayStart);

                Vector3f axisSeg = Vec4Ops::Seg(center, axis.v);
                const Math::Vector4f &endPt = rayEnd;
                Vector3f base(center.x, center.y, center.z);
                t = ((closestOnRay.y - base.y) * axisSeg.y + (closestOnRay.x - base.x) * axisSeg.x +
                     (closestOnRay.z - base.z) * axisSeg.z) /
                    ((endPt.x - base.x) * axisSeg.x + (endPt.y - base.y) * axisSeg.y + (endPt.z - base.z) * axisSeg.z);
                if (!(t < height))
                    t = height;
                float lo = -height;
                if (!(lo < t))
                    t = lo;

                Vec4Ops::Assign(center, Vec4Ops::Add(Vec4Ops::Scaled(axis.v, t), center));
                record->f30 = AngleToSphereEdgeDegrees(&rayStart, &rayEnd, &center, radius);
                record->writtenFields |= 0x40;
                break;
            }
            case NX_SHAPE_SPHERE: {
                NxSphereShape *sphere = static_cast<NxSphereShape *>(hit.shape);
                const float radius = sphere->getRadius();
                Math::Vector4f center;
                FromNxVec3Into(&center, sphere->getGlobalPosition());
                Math::Vector4f rayStart;
                FromNxVec3Into(&rayStart, ray.orig);
                Math::Vector4f rayEnd;
                FromNxVec3Into(&rayEnd, maxDistance * ray.dir + ray.orig);
                record->f30 = AngleToSphereEdgeDegrees(&rayStart, &rayEnd, &center, radius);
                record->writtenFields |= 0x40;
                break;
            }
            default:
                break;
            }
        }

        results->push_back(*record);
    }
    return true;
}

static __forceinline void SetRayHitPoint(Math::CollisionOutputParameter &out, const Vector3f &v)
{
    out.point.x = v.x;
    out.point.y = v.y;
    out.point.z = v.z;
    out.writtenFields |= 1;
}

static __forceinline void SetRayHitNormal(Math::CollisionOutputParameter &out, const Vector3f &v)
{
    out.normal.x = v.x;
    out.normal.y = v.y;
    out.normal.z = v.z;
    out.writtenFields |= 2;
}

// FUNCTION: 0x00829900
bool Physics::RaycastReportRay::onHit(const NxRaycastHit &hit)
{
    bool found = false;
    NxActor &actor = hit.shape->getActor();
    actor.getName();
    actor.getGroup();
    unsigned id = GetActorObjectId(&actor);
    if (ignored && id != ~0u)
    {
        for (std::vector<unsigned>::iterator it = ignored->begin(); !found && it != ignored->end(); ++it)
        {
            if (*it == id)
                found = true;
        }
    }
    if (!found)
    {
        Math::CollisionOutputParameter storage;
        Math::CollisionOutputParameter *__restrict record = &storage;
        PhysicsActor *owner = GetActorOwner(&actor);
        if (owner)
        {
            ISimulatable *value = owner->GetOwnerSimulatable();
            record->ownerSimulatable = value;
            record->writtenFields |= 8;
        }
        SetRayHitPoint(*record, ToNxVec3(hit.worldImpact));
        SetRayHitNormal(*record, ToNxVec3(hit.worldNormal));
        unsigned mask = hit.shape->getGroupsMask().bits0;
        record->collisionMask = mask;
        record->writtenFields |= 4;
        record->objectId = id;
        record->writtenFields |= 16;
        record->roomId = GetActorRoomId(&actor);
        record->soundMaterial = GetActorSoundMaterial(&actor);
        results->push_back(*record);
    }
    return true;
}

// FUNCTION: 0x00829B30
void Physics::PhysicsScene::ReleaseMaterialAndPrototype(void *name)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    std::map<ECBase::ECString, unsigned int> &names = materialNames.map;
    ECBase::ECString *key = static_cast<ECBase::ECString *>(*(void *volatile *)&name);
    unsigned int handle = names[*key];
    NxScene *__restrict scene = nxScene;
    name = scene->getMaterialFromIndex((NxMaterialIndex)handle);
    mutex.Lock(-1);
    PhysicsManager::Get()->Lock(true);
    nxScene->releaseMaterial(*(NxMaterial *)name);
    PhysicsManager::Get()->Unlock();
    mutex.Unlock();
    names.erase(*key);
    materials.RemoveValue((NxMaterial *&)name);
    EraseAndDeleteMaterialRecord(&prototypesByIndex, &handle, handle);
}

// FUNCTION: 0x00829C30
void Physics::PhysicsScene::QueueObjectRelease(void *object)
{
    NxShape *const *shapes = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    PhysicsActor *obj = static_cast<PhysicsActor *>(object);
    unsigned int i = 0;
    if (obj->GetNxActor(0) != 0)
    {
        do
        {
            NxActor *actor = obj->GetNxActor(i);
            unsigned int count = actor->getNbShapes();
            shapes = actor->getShapes();
            for (unsigned int k = 0; k < count; ++k)
            {
                DestroyShapeUserRecord(shapes[k]);
            }
            DestroyActorUserRecord(actor);
            ++i;
        } while (obj->GetNxActor(i) != 0);
    }
    obj->ReleaseOwner();
    obj->RemoveFromScene();
    objectReleaseQueue.push_back(reinterpret_cast<PhysicsActor *&>(object));
}

// FUNCTION: 0x00829D90
void Physics::PhysicsScene::QueueClothRelease(PhysicsCloth *cloth)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    clothReleaseQueue.push_back(cloth);
}

// FUNCTION: 0x00829E10
void Physics::PhysicsScene::QueueControllerRelease(IPhysicsController *controller)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    controllerReleaseQueue.push_back(controller);
}

// FUNCTION: 0x00829E90
void Physics::PhysicsScene::ProcessQueuedObjectReleases()
{
    PhysicsActor **cur = objectReleaseQueue.Begin();
    while (cur != objectReleaseQueue.End())
    {
        for (unsigned int i = 0; (*cur)->GetNxActor(i); ++i)
            RemoveVariableSetsOfActor((*cur)->GetNxActor(i));
        ++cur;
    }
    objectReleaseQueue.DeleteAll(false);
}

// FUNCTION: 0x00829F70
void Physics::PhysicsScene::ProcessQueuedClothReleases()
{
    PhysicsCloth **cur = clothReleaseQueue.Begin();
    while (cur != clothReleaseQueue.End())
    {
        NxCloth *cloth = (*cur)->nxCloth;
        if (cloth)
        {
            RemoveVariableSetsOfCloth(cloth);
            nxScene->releaseCloth(*cloth);
            (*cur)->nxCloth = 0;
        }
        NxClothMesh *mesh = (*cur)->nxClothMesh;
        if (mesh)
        {
            nxScene->getPhysicsSDK().releaseClothMesh(*mesh);
            (*cur)->nxClothMesh = 0;
        }
        ++cur;
    }
    clothReleaseQueue.DeleteAll(false);
}

// FUNCTION: 0x0082A070
void Physics::PhysicsScene::ProcessQueuedControllerReleases()
{
    IPhysicsController **cur = controllerReleaseQueue.Begin();
    for (;;)
    {
        IPhysicsController **end = controllerReleaseQueue.End();
        if (cur == end)
            break;
        ::NxController *c = static_cast<PhysicsControllerBox *>(*cur)->GetNxBoxController();
        if (c != 0)
        {
            void *p = c->getUserData();
            if (p != 0)
            {
                delete static_cast<ControllerHitReportBlock *>(p);
            }
            controllerManager->releaseController(*c);
        }
        cur = cur + 1;
    }
    controllerReleaseQueue.DeleteAll(false);
}

// FUNCTION: 0x0082A150
void Physics::PhysicsScene::PushFilterOps(int a, int b, int c)
{
    NxFilterOp o1, o2, o3;
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    FilterOps binding;
    binding.op0 = a;
    binding.op1 = b;
    binding.op2 = c;
    filterOps.push_back(binding);
    NxFilterOp e1 = (NxFilterOp)ToNxEnum(&a);
    NxFilterOp e2 = (NxFilterOp)ToNxEnum(&b);
    NxFilterOp e3 = (NxFilterOp)ToNxEnum(&c);
    mutex.Lock(-1);
    PhysicsManager::Get()->Lock(true);
    nxScene->lockQueries();
    nxScene->getFilterOps(o1, o2, o3);
    if (e1 != o1 || e2 != o2 || e3 != o3)
    {
        nxScene->setFilterOps(e1, e2, e3);
    }
    nxScene->unlockQueries();
    PhysicsManager::Get()->Unlock();
    mutex.Unlock();
}

// FUNCTION: 0x0082A2B0
Physics::UserDataEncoder::UserDataEncoder(int count, PhysicsScene *scene)
    : actorRecords(0), shapeRecords(0), encodedProperties(0)
{
    actorRecordCount = 0;
    shapeRecordCount = 0;
    properties = 0;
    propertiesCapacity = 0;
    this->scene = scene;
    actorRecords.Resize(count);
    shapeRecords.Resize(count * 2);
    encodedProperties.ReserveIfAboveSize(count * 2);
}

static __forceinline Physics::ActorUserRecord &AtActor(ECBase::ECDynArray<Physics::ActorUserRecord> &arr,
                                                       unsigned int index)
{
    return index < arr.size() ? arr.ElementAt(index) : ECBase::ECDynArray<Physics::ActorUserRecord>::s_default;
}

static __forceinline Physics::ShapeUserRecord &AtShape(ECBase::ECDynArray<Physics::ShapeUserRecord> &arr,
                                                       unsigned int index)
{
    return index < arr.size() ? arr.ElementAt(index) : ECBase::ECDynArray<Physics::ShapeUserRecord>::s_default;
}

static __forceinline void AppendValue(ECBase::ECDynArray<const char *> &buffers, const char *value,
                                      const char *const &entry)
{
    // The in-place append uses the buffer value already held by the caller.
    if (buffers.size() < buffers.capacity())
    {
        const char **last = buffers.RawLast();
        *last = value;
        buffers.RawLastRef() = last + 1;
    }
    else
    {
        buffers.insert(buffers.end(), entry);
    }
}

static __forceinline void AppendEncoded(Physics::UserDataEncoder *self, const char *const &entry,
                                        const ECBase::ECString &text)
{
    char *buffer = const_cast<char *>(entry);
    strcpy(buffer, text.ToNarrow().c_str());
    AppendValue(self->encodedProperties, buffer, entry);
}

#pragma strict_gs_check(on)
// FUNCTION: 0x0082A370
const char *Physics::UserDataEncoder::EncodeUserProperties(NxActor *actor)
{
    ECBase::ECString text;
    ECBase::ECString part;
    if (!actor->userData)
    {
        text.append(L"-1");
    }
    else
    {
        if (actorRecords.size() <= actorRecordCount)
            actorRecords.Resize(actorRecords.size() + 32);
        AtActor(actorRecords, actorRecordCount) = *static_cast<ActorUserRecord *>(actor->userData);
        AtActor(actorRecords, actorRecordCount).ResetObjectAndOwner();
        ECBase::ECString::Format(&part, L"%d", actorRecordCount);
        text.append(part);
        ++actorRecordCount;
    }

    unsigned int count = actor->getNbShapes();
    NxShape *const *shapeList = actor->getShapes();
    for (unsigned int i = 0; i < count; ++i)
    {
        if (!shapeList[i]->userData)
        {
            text.append(L",-1");
        }
        else
        {
            if (shapeRecords.size() <= shapeRecordCount)
                shapeRecords.Resize(shapeRecords.size() + 32);
            AtShape(shapeRecords, shapeRecordCount) = *static_cast<ShapeUserRecord *>(shapeList[i]->userData);
            AtShape(shapeRecords, shapeRecordCount).ResetOwner();
            ECBase::ECString::Format(&part, L",%d", shapeRecordCount);
            text.append(part);
            ++shapeRecordCount;
        }
    }
    char *result = new char[text.size() + 1];
    AppendEncoded(this, static_cast<const char *>(result), text);
    return result;
}

#pragma strict_gs_check(off)
// FUNCTION: 0x0082A6F0
void Physics::UserDataEncoder::NXU_notifyActor(NxActor *actor, const char *userProperties)
{
    if (scene != 0)
    {
        int len = strlen(userProperties);
        if (propertiesCapacity < len)
        {
            ::operator delete(properties);
            properties = (char *)::operator new(len + 1);
            propertiesCapacity = len;
        }
        char *dst = properties;
        const char *src = userProperties;
        char c;
        do
        {
            c = *src;
            *dst = c;
            src++;
            dst++;
        } while (c != 0);
        scene->RecordLoadedActor(actor);
        char *context = 0;
        char *token = strtok_s(properties, ",", &context);
        int id = atoi(token);
        ShapeUserRecord *shapeRecords = scene->shapeUserRecords;
        if (id != -1)
        {
            actor->userData = &scene->actorUserRecords[actorRecordCount];
            actorRecordCount++;
        }
        unsigned int count = actor->getNbShapes();
        NxShape *const *shapes = actor->getShapes();
        unsigned int i = 0;
        if (count > 0)
        {
            do
            {
                char *shapeToken = strtok_s(0, ",", &context);
                int shapeId = atoi(shapeToken);
                if (shapeId != -1)
                {
                    shapes[i]->userData = &shapeRecords[shapeRecordCount];
                    shapeRecordCount++;
                    shapes[i]->setGroup(5);
                }
                i++;
            } while (i < count);
        }
    }
}

// FUNCTION: 0x0082A810
void Physics::UserDataEncoder::NXU_notifyTriangleMesh(NxTriangleMesh *mesh, const char *)
{
    if (scene != 0)
    {
        scene->RecordLoadedTriangleMesh(mesh);
    }
}

// FUNCTION: 0x0082A830
bool Physics::PhysicsScene::SaveStaticPhysics(Pathfinding::Grid *grid, void **out, int *size, bool remove)
{
    if (!grid || (!out && !remove))
        return false;
    Math::Vector4f low(0, 0, 0), high(0, 0, 0);
    bool removed = false;
    unsigned count = nxScene->getNbActors();
    nxScene->getActors();
    NXU::NxuPhysicsCollection collection;
    NxBounds3 bounds;
    bounds.min = NxVec3(FLT_MAX, FLT_MAX, FLT_MAX);
    bounds.max = NxVec3(-FLT_MAX, -FLT_MAX, -FLT_MAX);
    UserDataEncoder encoder(count, this);
    for (unsigned i = 0; i < count; ++i)
    {
        bool found = false;
        NxActor *actor = nxScene->getActors()[i];
        unsigned n = actor->getNbShapes();
        NxShape *const *shapes = actor->getShapes();
        for (unsigned j = 0; j < n; ++j)
        {
            if (found)
                break;
            if (((shapes[j]->getGroupsMask().bits0 >> 23) & 1) != 0)
            {
                found = false;
            }
            else
            {
                shapes[j]->getWorldBounds(bounds);
                NxVec3 center, extent;
                center.x = bounds.min.x + bounds.max.x;
                center.y = bounds.min.y + bounds.max.y;
                center.z = bounds.min.z + bounds.max.z;
                center.x *= 0.5;
                center.y *= 0.5;
                center.z *= 0.5;
                bounds.getExtents(extent);
                AssignVec3(low, center - extent);
                AssignVec3(high, center + extent);
                found = grid->HasOpenCellInBox(&low, &high, 15.0f, sqrtf(200.0f));
                removed = !found;
            }
        }
        if (found)
        {
            NxActorDesc_Template<PhysicsAllocator> desc;
            __declspec(align(16)) ECBase::ECDynArray<NxShapeDesc *> savedShapes;
            actor->saveToDesc(desc);
            n = actor->getNbShapes();
            NxShape *const *shapeList = actor->getShapes();
            for (unsigned k = 0; k < n; ++k)
            {
                switch (shapeList[k]->getType())
                {
                case NX_SHAPE_PLANE: {
                    NxPlaneShapeDesc *d = new NxPlaneShapeDesc;
                    static_cast<NxPlaneShape *>(shapeList[k])->saveToDesc(*d);
                    desc.shapes.pushBack(d);
                    savedShapes.push_back(d);
                    break;
                }
                case NX_SHAPE_SPHERE: {
                    NxSphereShapeDesc *d = new NxSphereShapeDesc;
                    static_cast<NxSphereShape *>(shapeList[k])->saveToDesc(*d);
                    desc.shapes.pushBack(d);
                    savedShapes.push_back(d);
                    break;
                }
                case NX_SHAPE_BOX: {
                    NxBoxShapeDesc *d = new NxBoxShapeDesc;
                    static_cast<NxBoxShape *>(shapeList[k])->saveToDesc(*d);
                    desc.shapes.pushBack(d);
                    savedShapes.push_back(d);
                    break;
                }
                case NX_SHAPE_CAPSULE: {
                    NxCapsuleShapeDesc *d = new NxCapsuleShapeDesc;
                    static_cast<NxCapsuleShape *>(shapeList[k])->saveToDesc(*d);
                    desc.shapes.pushBack(d);
                    savedShapes.push_back(d);
                    break;
                }
                case NX_SHAPE_MESH: {
                    NxTriangleMeshShapeDesc *d = new NxTriangleMeshShapeDesc;
                    static_cast<NxTriangleMeshShape *>(shapeList[k])->saveToDesc(*d);
                    desc.shapes.pushBack(d);
                    savedShapes.push_back(d);
                    break;
                }
                default:
                    continue;
                }
            }
            desc.group = 5;
            for (unsigned j = 0; j < desc.shapes.size(); ++j)
            {
                desc.shapes[j]->group = 5;
            }
            NxActor *clone = nxScene->createActor(desc);
            if (clone->userData)
            {
                SetActorSoundMaterial(clone, GetActorSoundMaterial(clone));
            }
            const char *properties = encoder.EncodeUserProperties(clone);
            NXU::addActor(collection, *clone, properties, 0);
            nxScene->releaseActor(*clone);
            savedShapes.DeleteAll(false);
        }
        else if (remove && removed)
        {
            PhysicsActor *owner = GetActorOwner(actor);
            if (owner)
                owner->ReleaseNxActor(actor);
        }
    }
    if (out)
    {
        int dataSize = 0;
        void *data = NXU::saveCollectionToMemory(&collection, "Physics", NXU::FT_BINARY, false, false, 0, 0, dataSize);
        unsigned actors = encoder.actorRecordCount;
        unsigned shapes = encoder.shapeRecordCount;
        if ((int)actors > 0)
        {
            unsigned actorBytes = actors * 16;
            unsigned shapeBytes = shapes * 12;
            *size = dataSize + actorBytes + shapeBytes + 16;
            *out = ::operator new(*size);
            char *dest = (char *)*out;
            *(int *)dest = *size;
            dest += 4;
            *(unsigned *)dest = dataSize;
            dest += 4;
            memcpy(dest, data, dataSize);
            dest += dataSize;
            *(unsigned *)dest = actors;
            dest += 4;
            memcpy(dest, ActorRecordsData(encoder.actorRecords), actorBytes);
            dest += actorBytes;
            *(unsigned *)dest = shapes;
            dest += 4;
            memcpy(dest, ShapeRecordsData(encoder.shapeRecords), shapeBytes);
            NXU::releaseCollectionMemory(data);
            NXU::releasePersistentMemory();
        }
    }
    return true;
}

// FUNCTION: 0x0082B8D0
Physics::PhysicsObject::PhysicsObject(PhysicsScene *scene, void *owner)
    : IPhysicsObject(), actors((this->scene = scene, 0)), cloths(0), owner(static_cast<ISimulatable *>(owner))
{
    unk2C = 0;
}

// FUNCTION: 0x0082B950
inline void *Physics::PhysicsObject::FindActorBySimulatableNodeName(void *arg)
{
    ISimulatableNode *found = owner->FindSimulatableNodeByName(static_cast<const ECBase::ECString *>(arg));
    return static_cast<void *>(found->GetPhysicsActor());
}

// FUNCTION: 0x0082B990
bool Physics::PhysicsScene::LoadStaticPhysics(void *data, bool flag)
{
    char *cur = (char *)data;
    bool result = false;
    if (cur != 0)
    {
        cur += 4;
        int size = *(int *)cur;
        cur += 4;
        NxPhysicsSDK &sdk = nxScene->getPhysicsSDK();
        NXU::NxuPhysicsCollection *collection =
            NXU::loadCollection("Static Physics", flag ? NXU::FT_XML : NXU::FT_BINARY, cur, size);
        cur += size;
        unsigned int actorCount = *(unsigned int *)cur;
        cur += 4;
        if (actorCount != 0)
        {
            ActorUserRecord *records = new ActorUserRecord[actorCount];
            actorUserRecords = records;
            if (records)
                memcpy((void *)records, cur, actorCount * sizeof(ActorUserRecord));
        }
        cur += actorCount * sizeof(ActorUserRecord);
        unsigned int shapeCount = *(unsigned int *)cur;
        cur += 4;
        if (shapeCount != 0)
        {
            ShapeUserRecord *records = new ShapeUserRecord[shapeCount];
            shapeUserRecords = records;
            if (records)
                memcpy((void *)records, cur, shapeCount * sizeof(ShapeUserRecord));
        }
        ReleaseStaticSecondaryObjects();
        ReleaseStaticActors();
        if (collection != 0)
        {
            UserDataEncoder encoder(6000, this);
            if (NXU::instantiateCollection(collection, sdk, nxScene, 0, &encoder))
            {
                NXU::releaseCollection(collection);
                NXU::releasePersistentMemory();
                staticPhysicsLoaded = true;
                result = true;
            }
        }
        if (!result)
        {
            ReleaseStaticActors();
            ReleaseStaticSecondaryObjects();
            if (actorUserRecords != 0)
            {
                delete[] actorUserRecords;
                actorUserRecords = 0;
            }
            if (shapeUserRecords != 0)
            {
                delete[] shapeUserRecords;
                shapeUserRecords = 0;
            }
        }
    }
    return result;
}

#define DEFINE_VSP_CTOR(T)                                                                                             \
    template <>                                                                                                        \
    VariableSetPool<T>::VariableSetPool(unsigned int capacity) : blocks(0), items(0), count(0), mutex(false, 0)        \
    {                                                                                                                  \
        if (capacity > 0)                                                                                              \
        {                                                                                                              \
            Grow(capacity);                                                                                            \
        }                                                                                                              \
    }

#define DEFINE_VSP_ACQUIRE(T)                                                                                          \
    template <> T *VariableSetPool<T>::Acquire()                                                                       \
    {                                                                                                                  \
        T *p = Allocate();                                                                                             \
        if (p != 0)                                                                                                    \
        {                                                                                                              \
            new (p) T();                                                                                               \
        }                                                                                                              \
        return p;                                                                                                      \
    }

// The material table's operator[], out of line (CreateMaterial).
// FUNCTION: 0x0082BC80
template <> Physics::MaterialPrototype *&MaterialPrototypeHashMap::operator[](const unsigned int &key)
{
    iterator where = this->lower_bound(key);
    if (where == this->end())
    {
        where = this->insert(value_type(key, mapped_type())).first;
    }
    return (*where).second;
}

// FUNCTION: 0x0082BD10
template <> void MaterialPrototypeHashMap::_Mybase::clear()
{
    this->_List.clear();
    this->_Vec.assign(min_buckets + 1, this->end());
    this->_Mask = 1;
    this->_Maxidx = 1;
}

namespace Physics
{
// FUNCTION: 0x0082BE50
DEFINE_VSP_CTOR(PhysicsNxActorVariableSet<NxMat34>)

// FUNCTION: 0x0082BEE0
DEFINE_VSP_ACQUIRE(PhysicsNxActorVariableSet<NxMat34>)

// FUNCTION: 0x0082BF30
DEFINE_VSP_CTOR(PhysicsNxActorVariableSet<NxQuat>)

// FUNCTION: 0x0082BFC0
DEFINE_VSP_ACQUIRE(PhysicsNxActorVariableSet<NxQuat>)

// FUNCTION: 0x0082BFE0
DEFINE_VSP_CTOR(PhysicsNxActorVariableSet<NxVec3>)

// FUNCTION: 0x0082C070
DEFINE_VSP_ACQUIRE(PhysicsNxActorVariableSet<NxVec3>)

// FUNCTION: 0x0082C090
DEFINE_VSP_CTOR(PhysicsNxActorVariableSet_Unknown16)

// FUNCTION: 0x0082C120
DEFINE_VSP_CTOR(PhysicsNxClothVariableSet<float>)

// FUNCTION: 0x0082C1B0
DEFINE_VSP_ACQUIRE(PhysicsNxClothVariableSet<float>)
} // namespace Physics
#undef DEFINE_VSP_CTOR
#undef DEFINE_VSP_ACQUIRE

// FUNCTION: 0x0082C1D0
template <>
bool Physics::PhysicsScene::PhysicsEntityReport<unsigned int>::onEvent(unsigned int count, unsigned int *items)
{
    for (unsigned int i = 0; i < count; ++i)
    {
        bool found = false;
        if (ignoredIds)
        {
            unsigned int id = GetObjectId(items[i]);
            for (std::vector<unsigned int>::const_iterator it = ignoredIds->begin(); it != ignoredIds->end(); ++it)
            {
                if (id == *it)
                    found = true;
            }
        }
        if (!found)
            entities.push_back(items[i]);
    }
    return true;
}

// FUNCTION: 0x0082C2F0
void Physics::PhysicsScene::FlushDeferred()
{
    Multithreading::Mutex *m = &mutex;
    m->Lock(-1);
    PhysicsManager::Get()->Lock(true);
    ProcessQueuedObjectReleases();
    ProcessQueuedClothReleases();
    ProcessQueuedControllerReleases();
    for (IPhysicsVariableSet **cur = variableSets.Begin(); cur != variableSets.End(); ++cur)
    {
        (*cur)->Apply();
        ReleaseVariableSet(*cur);
    }
    PhysicsManager::Get()->Unlock();
    m->Unlock();
    variableSets.Clear(false);
}

// FUNCTION: 0x0082C400
Physics::PhysicsObject *Physics::PhysicsScene::CreatePhysicsObject(const float *position, void *owner)
{
    return new PhysicsObject(this, owner);
}

// FUNCTION: 0x0082C480
void Physics::PhysicsScene::MoveActorGlobalPose(NxActor *actor, const NxMat34 &pose)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    PhysicsNxActorVariableSet<NxMat34> *v = s_nxMat34VariableSetPool.Acquire();
    __declspec(align(4)) bool mute = muteActorPoseErrors;
    v->nxActor = actor;
    v->value = pose;
    v->moveGlobalPose = true;
    v->muteErrors = mute;
    if (resultsPending == false)
    {
        v->Apply();
        s_nxMat34VariableSetPool.Release(&v);
    }
    else
    {
        variableSets.push_back(v);
    }
}

// FUNCTION: 0x0082C580
void Physics::PhysicsScene::SetActorGlobalPose(NxActor *actor, const NxMat34 &pose)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    PhysicsNxActorVariableSet<NxMat34> *v = s_nxMat34VariableSetPool.Acquire();
    __declspec(align(4)) bool mute = muteActorPoseErrors;
    v->nxActor = actor;
    v->value = pose;
    v->moveGlobalPose = false;
    v->muteErrors = mute;
    if (!resultsPending)
    {
        v->Apply();
        s_nxMat34VariableSetPool.Release(&v);
    }
    else
    {
        variableSets.push_back(v);
    }
}

// FUNCTION: 0x0082C680
void Physics::PhysicsScene::SetActorGlobalOrientation(NxActor *actor, const NxQuat &orientation)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    // 0x0082BFC0 calls this pool's Allocate and constructs the set it returns.
    PhysicsNxActorVariableSet<NxQuat> *set = s_nxQuatVariableSetPool.Acquire();
    bool a = simulationEnabled;
    bool b = muteActorPoseErrors;
    set->nxActor = actor;
    set->value = orientation;
    set->moveGlobalPose = a;
    set->muteErrors = b;
    if (!resultsPending)
    {
        set->Apply();
        s_nxQuatVariableSetPool.Release(&set);
    }
    else
    {
        variableSets.push_back(set);
    }
}

// FUNCTION: 0x0082C770
void Physics::PhysicsScene::SetActorGlobalPosition(NxActor *actor, const NxVec3 &position)
{
    Multithreading::ScopedLock guard(&mutex, false);
    guard.Lock(-1);
    PhysicsNxActorVariableSet<NxVec3> *set = s_nxVec3VariableSetPool.Acquire();
    bool a = simulationEnabled;
    bool b = muteActorPoseErrors;
    set->nxActor = actor;
    set->value = position;
    set->moveGlobalPose = a;
    set->muteErrors = b;
    if (!resultsPending)
    {
        set->Apply();
        s_nxVec3VariableSetPool.Release(&set);
    }
    else
    {
        variableSets.push_back(set);
    }
}

// FUNCTION: 0x0082C860
void Physics::PhysicsScene::SetClothParameter(NxCloth *nxCloth, float value, int parameter)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    PhysicsNxClothVariableSet<float> *p = s_nxClothFloatVariableSetPool.Acquire();
    p->nxCloth = nxCloth;
    p->value = value;
    p->parameter = parameter;
    if (!resultsPending)
    {
        p->Apply();
        s_nxClothFloatVariableSetPool.Release(&p);
    }
    else
    {
        variableSets.push_back(p);
    }
}

// FUNCTION: 0x0082C930
void Physics::PhysicsScene::PopFilter()
{
    NxGroupsMask copy;
    Multithreading::Mutex *mp = &mutex;
    Multithreading::ScopedLock lock(mp, false);
    lock.Lock(-1);
    if (filterValues.empty())
        return;
    filterValues.pop_back();
    filterMasks0.pop_back();
    filterMasks1.pop_back();
    mutex.Lock(-1);
    PhysicsManager::Get()->Lock(true);
    nxScene->lockQueries();
    nxScene->setFilterBool(filterValues.back());
    nxScene->setFilterConstant0(filterMasks0.back());
    nxScene->setFilterConstant1(filterMasks1.back());
    bool want = filterValues.back();
    bool cur = nxScene->getFilterBool();
    if (cur != want)
    {
        nxScene->setFilterBool(want);
    }
    copy = filterMasks0.back();
    if (!GroupsMaskEquals(copy, nxScene->getFilterConstant0()))
    {
        nxScene->setFilterConstant0(copy);
    }
    copy = filterMasks1.back();
    if (!GroupsMaskEquals(copy, nxScene->getFilterConstant1()))
    {
        nxScene->setFilterConstant1(copy);
    }
    nxScene->unlockQueries();
    PhysicsManager::Get()->Unlock();
    mp->Unlock();
}

// FUNCTION: 0x0082CCC0
void Physics::PhysicsScene::Simulate()
{
    static unsigned char s_applySdkParameters = 0;
    static float s_skinWidth = 0.05f, s_sleepLinVelSquared = 0.0225f, s_sleepAngVelSquared = 0.0196f,
                 s_bounceThreshold = -0.2f, s_dynFrictScaling = 1.0f, s_staFrictScaling = 1.0f;
    static float s_sdkParam8 = 0, s_sdkParam68 = 0, s_sdkParam69 = 0, s_sdkParam73 = 0.001f;
    static float s_defaultMaterialValue24 = 0.5f, s_defaultMaterialValue14 = 0.5f, s_defaultMaterialValue1C = 0.5f,
                 s_defaultMaterialValue34 = 0.5f, s_defaultMaterialValue2C = 0.5f;
    static StaticVec3 s_upVector = {0, 0, 1, 1};
    // 0x00C1282C (immediately following s_upVector.z at 0x00C12828; likely the 4th component of {0,0,1,1} in the exe).
    static float s_vectorScaleDivisor = 1.0f;
    static unsigned char s_enableSse = 0;
    static const float s_minStepSeconds = 0.01666666753590107f;
    register int one = 1;
    if (s_applySdkParameters == one)
    {
        s_applySdkParameters = false;
        NxPhysicsSDK &p = nxScene->getPhysicsSDK();
        p.setParameter((NxParameter)one, s_skinWidth);
        p.setParameter((NxParameter)2, s_sleepLinVelSquared);
        p.setParameter((NxParameter)3, s_sleepAngVelSquared);
        p.setParameter((NxParameter)4, s_bounceThreshold);
        p.setParameter((NxParameter)5, s_dynFrictScaling);
        p.setParameter((NxParameter)6, s_staFrictScaling);
        p.setParameter((NxParameter)8, s_sdkParam8);
        p.setParameter((NxParameter)0x44, s_sdkParam68);
        p.setParameter((NxParameter)0x45, s_sdkParam69);
        p.setParameter((NxParameter)0x49, s_sdkParam73);
        nxScene->setTiming(s_maxTimestep, s_maxIterations,
                           s_accumulateTimeSteps == 1 ? NX_TIMESTEP_VARIABLE : NX_TIMESTEP_FIXED);
        NxMaterial *m = nxScene->getMaterialFromIndex(0);
        m->setRestitution(s_defaultMaterialValue24);
        m->setDynamicFriction(s_defaultMaterialValue14);
        m->setStaticFriction(s_defaultMaterialValue1C);
        m->setStaticFrictionV(s_defaultMaterialValue34);
        m->setDynamicFrictionV(s_defaultMaterialValue2C);
        float inv;
        if (s_vectorScaleDivisor != 0.0f)
            inv = 1.0f / s_vectorScaleDivisor;
        else
            inv = 1.0f;
        m->setDirOfAnisotropy(ToNxVec3((s_upVector * inv).data()));
        unsigned f;
        if (s_enableSse == 1)
            f = m->getFlags() | 1;
        else
            f = m->getFlags() & 0xfffffffe;
        m->setFlags(f);
    }
    if (!nxScene)
        return;
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    FlushDeferred();
    contactReport.contacts.Clear(false);
    if (simulationEnabled)
    {
        float dt = PhysicsManager::Get()->GetTimer()->GetDeltaSeconds();
        if (s_accumulateTimeSteps)
        {
            unkCC = unkCC + dt;
            if (paused)
            {
                mutex.Lock(-1);
                PhysicsManager::Get()->Lock(true);
                nxScene->simulate(0.0f);
                nxScene->flushStream();
                unkCC = 0.0f;
                resultsPending = true;
                return;
            }
            if (unkCC > 0.10000000149011612)
            {
                Lock(true);
                nxScene->simulate(0.1f);
                nxScene->flushStream();
                unkCC = 0.0f;
                resultsPending = true;
                return;
            }
            if (unkCC > s_minStepSeconds)
            {
                Lock(true);
                nxScene->simulate(unkCC);
                nxScene->flushStream();
                unkCC = 0.0f;
                resultsPending = true;
                return;
            }
            return;
        }
        else
        {
            mutex.Lock(-1);
            PhysicsManager::Get()->Lock(true);
            if (paused)
                dt = 0.0f;
            else if (dt > 1.0f)
                dt = 1.0f;
            nxScene->simulate(dt);
            nxScene->flushStream();
        }
        resultsPending = one;
    }
}

// FUNCTION: 0x0082D0B0
unsigned int Physics::PhysicsScene::CreateMaterial(MaterialPrototype *prototype)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    if (prototype->name.EqualsNoCase(L"BADNAME"))
    {
        return 0;
    }
    NxMaterialDesc desc;
    desc.dynamicFriction = prototype->dynamicFriction;
    desc.staticFriction = prototype->staticFriction;
    desc.restitution = prototype->restitution;
    desc.dynamicFrictionV = prototype->dynamicFrictionV;
    desc.staticFrictionV = prototype->staticFrictionV;
    desc.dirOfAnisotropy = ToNxVec3(&prototype->anisotropyDirection.x);
    desc.flags = prototype->IsAnisotropic();
    desc.frictionCombineMode = (NxCombineMode)ToNxEnum((int *)&prototype->frictionCombineMode);
    desc.restitutionCombineMode = (NxCombineMode)ToNxEnum((int *)&prototype->restitutionCombineMode);
    mutex.Lock(-1);
    Physics::PhysicsManager::Get()->Lock(true);
    NxMaterial *material = nxScene->createMaterial(desc);
    Physics::PhysicsManager::Get()->Unlock();
    mutex.Unlock();
    materials.push_back(material);
    NxMaterialIndex nxIndex = material->getMaterialIndex();
    unsigned int index = nxIndex;
    prototypesByIndex[index] = prototype;
    materialNames.map[prototype->name] = index;
    return index;
}

// FUNCTION: 0x0082D270
void Physics::PhysicsScene::ReleaseAllMaterials()
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    for (NxMaterial **cur = materials.Begin(); cur != materials.End(); ++cur)
    {
        nxScene->releaseMaterial(**cur);
    }
    materials.Clear(false);
    prototypesByIndex.clear();
    materialNames.map.clear();
}

// FUNCTION: 0x0082D410
Physics::PhysicsScene::~PhysicsScene()
{
    ReleaseAllMaterials();
    for (MaterialPrototype **cur = materialPrototypes.Begin(); cur != materialPrototypes.End(); ++cur)
    {
        MaterialPrototype *prototype = *cur;
        if (prototype)
        {
            delete prototype;
        }
    }
    ProcessQueuedObjectReleases();
    ProcessQueuedClothReleases();
    ProcessQueuedControllerReleases();
    ReleaseStaticActors();
    ReleaseStaticSecondaryObjects();
    while (nxScene->getNbActors() > 0)
    {
        NxActor *actor = nxScene->getActors()[0];
        unsigned int count = actor->getNbShapes();
        NxShape *const *shapes = actor->getShapes();
        for (unsigned int i = 0; i < count; ++i)
            DestroyShapeUserRecord(shapes[i]);
        PhysicsActor *owner = GetActorOwner(actor);
        if (owner)
        {
            delete owner;
        }
        else
        {
            DestroyActorUserRecord(actor);
            nxScene->releaseActor(*actor);
        }
    }
    NxReleaseControllerManager(controllerManager);
    nxScene->getPhysicsSDK().releaseScene(*nxScene);
    if (actorUserRecords)
    {
        delete[] actorUserRecords;
        actorUserRecords = 0;
    }
    if (shapeUserRecords)
    {
        delete[] shapeUserRecords;
        shapeUserRecords = 0;
    }
    maskBufferCount = 0;
    opsBufferCount = 0;
}

// FUNCTION: 0x0082D7B0
inline void Physics::PhysicsScene::EnableSimulation()
{
    simulationEnabled = true;
}

// FUNCTION: 0x0082D7C0
inline void Physics::PhysicsScene::DisableSimulation()
{
    simulationEnabled = false;
}

// FUNCTION: 0x0082D7D0
inline bool Physics::PhysicsScene::IsSimulationEnabled()
{
    return simulationEnabled;
}

// FUNCTION: 0x0082D7E0
inline bool Physics::PhysicsScene::IsStaticPhysicsLoaded()
{
    return staticPhysicsLoaded;
}

// FUNCTION: 0x0082D7F0
inline void Physics::PhysicsScene::Step()
{
    Simulate();
    FetchResults();
}

// FUNCTION: 0x0082D800
void Physics::PhysicsScene::ReleaseMaterial(void *name)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    std::map<ECBase::ECString, unsigned int> &m = materialNames.map;
    ECBase::ECString *key = static_cast<ECBase::ECString *>(*(void *volatile *)&name);
    unsigned int handle = m[*key];
    name = nxScene->getMaterialFromIndex((NxMaterialIndex)handle);
    mutex.Lock(-1);
    PhysicsManager::Get()->Lock(true);
    nxScene->releaseMaterial(*(NxMaterial *)name);
    PhysicsManager::Get()->Unlock();
    mutex.Unlock();
    m.erase(*key);
    materials.RemoveValue((NxMaterial *&)name);
    prototypesByIndex.erase(handle);
}

static __forceinline const Math::Vector4f &AsVec4(const float *p)
{
    return *reinterpret_cast<const Math::Vector4f *>(p);
}

static __forceinline const CapsuleVec &AsCapsuleVec(const float *p)
{
    return *reinterpret_cast<const CapsuleVec *>(p);
}

// FUNCTION: 0x0082D900
void Physics::PhysicsScene::PushFilter(bool value, const NxGroupsMask &a, const NxGroupsMask &b)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    filterValues.push_back(value);
    filterMasks0.push_back(a);
    filterMasks1.push_back(b);
    mutex.Lock(-1);
    PhysicsManager::Get()->Lock(true);
    nxScene->lockQueries();
    if (nxScene->getFilterBool() != value)
    {
        nxScene->setFilterBool(value);
    }
    bool diffA = !GroupsMaskEquals(nxScene->getFilterConstant0(), a);
    if (diffA)
    {
        nxScene->setFilterConstant0(a);
    }
    bool diffB = !GroupsMaskEquals(nxScene->getFilterConstant1(), b);
    if (diffB)
    {
        nxScene->setFilterConstant1(b);
    }
    nxScene->unlockQueries();
    PhysicsManager::Get()->Unlock();
    mutex.Unlock();
}

// FUNCTION: 0x0082DA80
Physics::PhysicsScene::PhysicsScene(NxScene *scene, PhysicsWorld *owner, bool enabled)
    : mutex(true, 7), nxScene(scene), world(owner), materialNames(0), materials(0), materialPrototypes(0),
      simulationEnabled(enabled), paused(false), unkCC(0.0f), resultsPending(false), dynamicActors(0), loadedActors(0),
      loadedMeshes(0), variableSets(0), objectReleaseQueue(0), clothReleaseQueue(0), controllerReleaseQueue(0),
      filterMasks0(0), filterMasks1(0), filterOps(0), muteActorPoseErrors(false), unk189(false),
      promoteStaticToKinematic(false), staticPhysicsLoaded(false), maskBufferCount(0), actorUserRecords(0),
      opsBufferCount(0), shapeUserRecords(0)
{
    controllerManager = NxCreateControllerManager(PhysicsAllocator::Get());
    nxScene->setUserContactReport(&contactReport);
    nxScene->setUserTriggerReport(&triggerReport);
    nxScene->setUserActorPairFiltering(&s_actorPairFiltering);
    nxScene->userData = this;

    for (int group = 0; group < 32; ++group)
    {
        for (int other = 0; other < 32; ++other)
        {
            nxScene->setGroupCollisionFlag(group, other, false);
        }
    }
    nxScene->setGroupCollisionFlag(1, 5, true);
    nxScene->setGroupCollisionFlag(6, 5, true);
    nxScene->setGroupCollisionFlag(3, 4, true);
    nxScene->setGroupCollisionFlag(8, 4, true);
    nxScene->setActorGroupPairFlags(6, 5, NX_NOTIFY_ON_TOUCH);
    nxScene->setActorGroupPairFlags(8, 4, NX_NOTIFY_ALL);

    {
        MaterialPrototype *__restrict prototype = new MaterialPrototype;
        prototype->dynamicFriction = 0.5f;
        prototype->staticFriction = 0.5f;
        prototype->restitution = 0.7f;
        MaterialPrototype *const storedMaterial = prototype;
        prototype->name.Assign(L"DefaultTest");
        __assume(storedMaterial == prototype);
        materialPrototypes.push_back(storedMaterial);
        CreateMaterial(prototype);
    }

    nxScene->setTiming(s_maxTimestep, s_maxIterations, (NxTimeStepMethod)(s_accumulateTimeSteps == 1));
    NxGroupsMask mask;
    mask.bits0 = 0;
    mask.bits1 = 0;
    mask.bits2 = 0;
    mask.bits3 = 0;
    PushFilter(false, mask, mask);
    PushFilterOps(NX_FILTEROP_AND, NX_FILTEROP_AND, NX_FILTEROP_AND);
}

static __forceinline const Math::Vector4f &SweepCapsuleTop(const Math::Vector4f &start, Math::Vector4f &top)
{
    const Math::Vector4f offset(0.0f, 0.0f, 0.1f);
    top.v = _mm_add_ps(start.v, offset.v);
    return top;
}

static __forceinline const Math::Vector4f &SweepCapsuleMotion(const Math::Vector4f &start, const Math::Vector4f &end,
                                                              Math::Vector4f &motion)
{
    __m128 v = start.v;
    v = _mm_sub_ps(end.v, v);
    motion.v = v;
    return motion;
}

// FUNCTION: 0x0082DEB0
bool Physics::PhysicsScene::RaycastClosestSegment(RaycastResult *out, const float *originPtr, const float *endPtr,
                                                  unsigned filter, bool flag)
{
    const AlignedVec3 &origin = *(const AlignedVec3 *)originPtr;
    const AlignedVec3 &end = *(const AlignedVec3 *)endPtr;
    struct Locals
    {
        Multithreading::ScopedLock lock;
        NxRay ray;
        __forceinline Locals(void *m) : lock(m, false)
        {
        }
    };
    NxGroupsMask mask;
    const AlignedVec3 *saved = &origin;
    Locals locals(&mutex);
    locals.lock.Lock(-1);
    AlignedVec3 delta;
    *(__m128 *)&delta = _mm_sub_ps(*(const __m128 *)&end, *(const __m128 *)&origin);
    float len2 = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    float len = sqrtf(len2);
    if (len <= 1e-6f)
        return false;
    NxRaycastHit hit;
    locals.ray.NxRay::NxRay(ToNxVec3(&saved->x),
                            ToNxVec3((const float *)::Vector3::DivideScalar(&AlignedVec3(), &delta, len)));
    NxRay &ray = locals.ray;
    mask.bits0 = filter;
    mask.bits1 = 0;
    mask.bits2 = 0;
    mask.bits3 = 0;
    PushFilter(true, mask, mask);
    PushFilterOps(0, 0, 0);
    NxShape *shape;
    if (flag)
        shape = nxScene->raycastClosestBounds(ray, NX_ALL_SHAPES, hit, 0xffffffff, len, 0xffffffff, &mask);
    else
        shape = nxScene->raycastClosestShape(ray, NX_ALL_SHAPES, hit, 0xffffffff, len, 0xffffffff, &mask, 0);
    PopFilterOps();
    PopFilter();
    if (shape && hit.distance < len)
    {
        SetHitPoint(out, ToNxVec3(hit.worldImpact));
        SetHitNormal(out, ToNxVec3(hit.worldNormal));
        unsigned group = shape->getGroupsMask().bits0;
        out->writtenFields |= 4;
        out->collisionMask = group;
        NxActor *obj = &shape->getActor();
        void *owner = GetActorOwner(obj);
        if (owner)
        {
            out->physicsActor = (int)owner;
            ISimulatable *v = static_cast<PhysicsActor *>(owner)->GetOwnerSimulatable();
            out->writtenFields |= 8;
            out->ownerSimulatable = v;
        }
        // Exe emits the GetActorObjectId lookup and out->objectId store twice; kept verbatim for byte accuracy.
        unsigned id = GetActorObjectId(obj);
        out->writtenFields |= 16;
        out->objectId = id;
        id = GetActorObjectId(obj);
        out->writtenFields |= 16;
        out->objectId = id;
        out->roomId = GetActorRoomId(obj);
        out->soundMaterial = GetActorSoundMaterial(obj);
    }
    return shape != 0;
}

// FUNCTION: 0x0082E1C0
bool Physics::PhysicsScene::RaycastClosestSegmentMasked(void *out, const float *start, const float *end, unsigned mask,
                                                        unsigned filter, bool masked)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    __declspec(align(16)) float d[4];
    __m128 a = *(const __m128 *)start;
    *(__m128 *)d = _mm_sub_ps(*(const __m128 *)end, a);
    float len2 = (d[0] * d[0] + d[1] * d[1]) + d[2] * d[2];
    if (len2 <= 1e-6f)
    {
        return false;
    }
    {
        float len = sqrtf(len2);
        if (len <= 1e-6f)
        {
            return false;
        }
        {
            __declspec(align(16)) float nd[4];
            NxRay ray(ToNxVec3(start), ToNxVec3((const float *)::Vector3::DivideScalar(nd, d, len)));
            NxGroupsMask f;
            f.bits0 = mask;
            f.bits1 = 0;
            f.bits2 = 0;
            f.bits3 = 0;
            RaycastReportClosest rep(out, mask, filter, len);
            PushFilter(true, f, f);
            PushFilterOps(0, 0, 0);
            unsigned hit;
            if (masked)
            {
                hit = nxScene->raycastAllBounds(ray, rep, NX_ALL_SHAPES, 0xffffffff, len, 0xffffffff, &f);
            }
            else
            {
                hit = nxScene->raycastAllShapes(ray, rep, NX_ALL_SHAPES, 0xffffffff, len, 0xffffffff, &f);
            }
            PopFilterOps();
            PopFilter();
            return hit > 0;
        }
    }
    return false;
}

// FUNCTION: 0x0082E420
void Physics::PhysicsScene::RaycastAllSegment(void *hits, const float *origin, const float *end, unsigned mask, int p5,
                                              bool p6)
{
    const float *b = end;
    const float *a = origin;
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    __declspec(align(16)) float d[4];
    SubtractVec(*(__m128 *)d, *(const __m128 *)a, *(const __m128 *)b);
    float len2 = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
    if (len2 <= 0.000001f)
        return;
    {
        float len = sqrtf(len2);
        if (len <= 0.000001f)
            return;
        {
            __declspec(align(16)) float scaled[4];
            NxRay ray(ToNxVec3(a), ToNxVec3((float *)::Vector3::DivideScalar(scaled, d, len)));
            NxGroupsMask filter;
            filter.bits0 = mask;
            filter.bits1 = 0;
            filter.bits2 = 0;
            filter.bits3 = 0;
            RaycastReportAll report(hits, len, mask, p5, &ray, p6);
            PushFilter(true, filter, filter);
            PushFilterOps(0, 0, 0);
            nxScene->raycastAllShapes(ray, report, NX_ALL_SHAPES, 0xffffffff, len, 0xffffffff, &filter);
            PopFilterOps();
            PopFilter();
        }
    }
}

// FUNCTION: 0x0082E620
bool Physics::PhysicsScene::RaycastClosestRay(RaycastResult *out, const float *originPtr, const float *dirPtr,
                                              unsigned hitMask, unsigned flag)
{
    const AlignedVec3 &origin = *(const AlignedVec3 *)originPtr;
    const AlignedVec3 &dir = *(const AlignedVec3 *)dirPtr;
    struct Locals
    {
        NxGroupsMask mask;
        Multithreading::ScopedLock lock;
        NxRay ray;
        __forceinline Locals(void *mutex) : lock(mutex, false)
        {
        }
    };
    NxRaycastHit hit;
    __declspec(align(16)) Locals locals(&mutex);
    locals.lock.Lock(-1);
    locals.ray.NxRay::NxRay(ToNxVec3(&origin.x), ToNxVec3(&dir.x));
    NxGroupsMask *mask = &locals.mask;
    NxRay &ray = locals.ray;
    mask->bits0 = flag;
    mask->bits1 = 0;
    mask->bits2 = 0;
    mask->bits3 = 0;
    PushFilter(true, *mask, *mask);
    PushFilterOps(0, 0, 0);
    NxShape *shape = nxScene->raycastClosestShape(ray, NX_ALL_SHAPES, hit, hitMask, NX_MAX_F32, 0xffffffff, mask, 0);
    PopFilterOps();
    PopFilter();
    if (shape != 0)
    {
        SetHitPoint(out, ToNxVec3(hit.worldImpact));
        SetHitNormal(out, ToNxVec3(hit.worldNormal));
        unsigned group = shape->getGroupsMask().bits0;
        out->writtenFields |= 4;
        out->collisionMask = group;
        NxActor *obj = &shape->getActor();
        obj->getGroup();
        void *owner = GetActorOwner(obj);
        if (owner != 0)
        {
            out->physicsActor = (int)owner;
            ISimulatable *uv = static_cast<PhysicsActor *>(owner)->GetOwnerSimulatable();
            out->writtenFields |= 8;
            out->ownerSimulatable = uv;
        }
        unsigned oid = GetActorObjectId(obj);
        out->writtenFields |= 0x10;
        out->objectId = oid;
        unsigned rid = GetActorRoomId(obj);
        out->roomId = rid;
        int sm = GetActorSoundMaterial(obj);
        out->soundMaterial = sm;
    }
    return shape != 0;
}

// FUNCTION: 0x0082E830
void Physics::PhysicsScene::RaycastAllRay(void *hits, const float *origin, const float *dir, unsigned mask, int p5)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    NxRay ray(ToNxVec3(origin), ToNxVec3(dir));
    RaycastReportRay report(hits);
    NxGroupsMask groups;
    groups.bits0 = mask;
    groups.bits1 = 0;
    groups.bits2 = 0;
    groups.bits3 = 0;
    PushFilter(1, groups, groups);
    PushFilterOps(0, 0, 0);
    nxScene->raycastAllShapes(ray, report, NX_ALL_SHAPES, 0xffffffff, NX_MAX_F32, 0xffffffff, &groups);
    PopFilterOps();
    PopFilter();
}

// FUNCTION: 0x0082E980
bool Physics::PhysicsScene::OverlapSphere(void *hitsPtr, const float *center, float radius, unsigned mask,
                                          void *filterArg)
{
    ECBase::ECDynArray<Math::CollisionOutputParameter> *hits =
        static_cast<ECBase::ECDynArray<Math::CollisionOutputParameter> *>(hitsPtr);
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    PhysicsEntityReport<NxShape *> report(static_cast<const std::vector<unsigned int> *>(filterArg));
    NxSphere sphere(ToNxVec3(center), radius);
    NxGroupsMask filter;
    filter.bits0 = mask;
    filter.bits1 = 0;
    filter.bits2 = 0;
    filter.bits3 = 0;
    report.entities.Clear(false);
    PushFilter(true, filter, filter);
    PushFilterOps(0, 0, 0);
    int n = report.entities.InlineSize();
    nxScene->overlapSphereShapes(sphere, NX_ALL_SHAPES, n, 0, &report, 0xffffffff, &filter, true);
    PopFilterOps();
    PopFilter();
    NxShape **end;
    NxShape **begin;
    report.entities.GetRange(&begin, &end);
    NxShape **it = begin;
    while (it != end)
    {
        Math::CollisionOutputParameter e;
        NxActor *actor = &(*it)->getActor();
        PhysicsActor *owner = GetActorOwner(actor);
        if (owner)
        {
            e.ownerSimulatable = owner->GetOwnerSimulatable();
            e.writtenFields |= 8;
        }
        e.collisionMask = mask;
        e.writtenFields |= 4;
        e.objectId = GetActorObjectId(actor);
        e.writtenFields |= 16;
        e.roomId = GetActorRoomId(actor);
        e.soundMaterial = GetActorSoundMaterial(actor);
        hits->push_back(e);
        ++it;
    }
    return hits->InlineSize() > 0;
}

// FUNCTION: 0x0082EC20
bool Physics::PhysicsScene::OverlapCapsule(const float *p0Ptr, const float *p1Ptr, float radius, unsigned mask,
                                           void *hitsPtr, void *filterArg)
{
    ECBase::ECDynArray<Math::CollisionOutputParameter> *hits =
        static_cast<ECBase::ECDynArray<Math::CollisionOutputParameter> *>(hitsPtr);
    NxGroupsMask filter;
    int n;
    NxShape **begin;
    NxShape **end;
    int count = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    PhysicsEntityReport<NxShape *> report(static_cast<const std::vector<unsigned int> *>(filterArg));
    NxCapsule capsule(NxSegment(ToNxVec3(p0Ptr), ToNxVec3(p1Ptr)), radius);
    filter.bits0 = mask;
    filter.bits1 = 0;
    filter.bits2 = 0;
    filter.bits3 = 0;
    report.entities.Clear(false);
    PushFilter(true, filter, filter);
    PushFilterOps(0, 0, 0);
    n = report.entities.InlineSize();
    nxScene->overlapCapsuleShapes(capsule, NX_ALL_SHAPES, n, 0, &report, 0xffffffff, &filter, true);
    PopFilterOps();
    PopFilter();
    NxBounds3 box;
    const CapsuleVec &p0 = AsCapsuleVec(p0Ptr);
    const CapsuleVec &p1 = AsCapsuleVec(p1Ptr);
    box.setCenterExtents(ToNxVec3(&DivideCapsuleVec(p0 + p1, 2.0f, CapsuleVec()).x),
                         NxVec3(radius, radius, p1.z - p0.z));
    PhysicsEntityReport<unsigned int> ids(0);
    report.entities.GetRange(&begin, &end);
    for (; begin != end; ++begin)
    {
        NxShape *shape = *begin;
        NxActor *actor = &shape->getActor();
        if (shape->getType() == NX_SHAPE_MESH)
        {
            if (((NxTriangleMeshShape *)shape)->overlapAABBTriangles(box, 3, &ids))
                ++count;
        }
        else
        {
            ++count;
        }
        if (hits)
        {
            Math::CollisionOutputParameter e;
            PhysicsActor *owner = GetActorOwner(actor);
            if (owner)
            {
                e.ownerSimulatable = owner->GetOwnerSimulatable();
                e.writtenFields |= 8;
            }
            e.collisionMask = shape->getGroupsMask().bits0;
            e.writtenFields |= 4;
            e.objectId = GetActorObjectId(actor);
            e.writtenFields |= 16;
            e.roomId = GetActorRoomId(actor);
            e.soundMaterial = GetActorSoundMaterial(actor);
            hits->push_back(e);
        }
    }
    return count > 0;
}

// FUNCTION: 0x0082F0D0
bool Physics::PhysicsScene::OverlapBox(void *hitsPtr, const float *p0Ptr, const float *p1Ptr, float height, float width,
                                       unsigned mask, void *filterArg)
{
    ECBase::ECDynArray<Math::CollisionOutputParameter> *hits =
        static_cast<ECBase::ECDynArray<Math::CollisionOutputParameter> *>(hitsPtr);
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    PhysicsEntityReport<NxShape *> report(static_cast<const std::vector<unsigned int> *>(filterArg));
    const Math::Vector4f &p0 = AsVec4(p0Ptr);
    const Math::Vector4f &p1 = AsVec4(p1Ptr);
    struct __declspec(align(16)) DirVec : ::Vector3
    {
        float w;
        __forceinline DirVec(__m128 m)
        {
            _mm_store_ps(&x, m);
        }
    };
    DirVec dir(_mm_sub_ps(p1.v, p0.v));
    Math::Vector4f extents;
    extents.x = width;
    float length = sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    extents.y = width + length * 0.5f;
    float &lift = extents.z;
    lift = height * 0.5f;
    Math::Vector4f sum(_mm_add_ps(p0.v, p1.v));
    Math::Vector4f center(sum.x * 0.5f, sum.y * 0.5f, sum.z * 0.5f);
    center.z += lift;
    Quaternion orientation = Quaternion::FromYawPitchRoll(::Vector3::ToAngle(dir), ::Vector3::Elevation(&dir), 0.0f);
    NxMat33 rotation;
    {
        NxQuat q;
        rotation.fromQuat(*static_cast<NxQuat *>(ToNxQuat(&q, &orientation)));
    }
    NxBox box(ToNxVec3(&center.x), ToNxVec3(&extents.x), rotation);
    NxGroupsMask filter;
    filter.bits0 = mask;
    filter.bits1 = 0;
    filter.bits2 = 0;
    filter.bits3 = 0;
    report.entities.Clear(false);
    PushFilter(true, filter, filter);
    PushFilterOps(0, 0, 0);
    int n = report.entities.InlineSize();
    nxScene->overlapOBBShapes(box, NX_ALL_SHAPES, n, 0, &report, 0xffffffff, &filter, true);
    PopFilterOps();
    PopFilter();
    NxShape **end;
    NxShape **begin;
    report.entities.GetRange(&begin, &end);
    for (NxShape **it = begin; it != end; ++it)
    {
        Math::CollisionOutputParameter e;
        NxActor *actor = &(*it)->getActor();
        PhysicsActor *owner = GetActorOwner(actor);
        if (owner)
        {
            e.ownerSimulatable = owner->GetOwnerSimulatable();
            e.writtenFields |= 8;
        }
        e.collisionMask = mask;
        e.writtenFields |= 4;
        e.objectId = GetActorObjectId(actor);
        e.writtenFields |= 16;
        e.roomId = GetActorRoomId(actor);
        e.soundMaterial = GetActorSoundMaterial(actor);
        hits->push_back(e);
    }
    return hits->InlineSize() > 0;
}

// FUNCTION: 0x0082F600
bool Physics::PhysicsScene::SweepCapsule(void *hitsPtr, const float *startPtr, const float *endPtr, float radius,
                                         unsigned mask, void *filterArg)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    PhysicsEntityReport<NxSweepQueryHit> report(static_cast<const std::vector<unsigned int> *>(filterArg));
    const Math::Vector4f &start = AsVec4(startPtr);
    const Math::Vector4f &end = AsVec4(endPtr);
    NxCapsule capsule(NxSegment(ToNxVec3(&start.x), ToNxVec3(&SweepCapsuleTop(start, Math::Vector4f()).x)), radius);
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
    nxScene->linearCapsuleSweep(capsule, ToNxVec3(&SweepCapsuleMotion(start, end, Math::Vector4f()).x),
                                NX_SF_STATICS | NX_SF_DYNAMICS | NX_SF_ALL_HITS, 0, n, 0, &report, 0xffffffff, &filter);
    PopFilterOps();
    PopFilter();
    PhysicsManager::Get()->Unlock();
    mutex.Unlock();
    NxSweepQueryHit *finish;
    NxSweepQueryHit *begin;
    report.entities.GetRange(&begin, &finish);
    while (begin != finish)
    {
        if (begin->hitShape->userData)
        {
            Math::CollisionOutputParameter e;
            NxActor *actor = &begin->hitShape->getActor();
            PhysicsActor *owner = GetActorOwner(actor);
            if (owner)
            {
                e.ownerSimulatable = owner->GetOwnerSimulatable();
                e.writtenFields |= 8;
            }
            SetHitPoint(&e, ToNxVec3(begin->point));
            SetHitNormal(&e, ToNxVec3(begin->normal));
            e.collisionMask = mask;
            e.writtenFields |= 4;
            e.objectId = GetActorObjectId(actor);
            e.writtenFields |= 16;
            e.roomId = GetActorRoomId(actor);
            e.soundMaterial = GetActorSoundMaterial(actor);
            static_cast<ECBase::ECDynArray<Math::CollisionOutputParameter> *>(hitsPtr)->push_back(e);
        }
        ++begin;
    }
    return static_cast<ECBase::ECDynArray<Math::CollisionOutputParameter> *>(hitsPtr)->InlineSize() > 0;
}

float Physics::PhysicsScene::s_maxTimestep = 0.033333335f;

int Physics::PhysicsScene::s_maxIterations = 1;

bool Physics::PhysicsScene::s_accumulateTimeSteps;

// FUNCTION: 0x0082FA20
bool Physics::PhysicsScene::SweepBox(void *hitsPtr, const float *startPtr, const float *endPtr, float height,
                                     float width, unsigned mask, void *filterArg)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    PhysicsEntityReport<NxSweepQueryHit> report(static_cast<const std::vector<unsigned int> *>(filterArg));
    const Math::Vector4f &start = AsVec4(startPtr);
    const Math::Vector4f &end = AsVec4(endPtr);
    Math::Vector4f extents(width, width, height * 0.5f);
    Math::Vector4f dir;
    SweepCapsuleMotion(start, end, dir);
    Math::Vector4f center;
    float *xyz = &center.x;
    xyz[0] = start.x;
    xyz[1] = start.y;
    xyz[2] = start.z;
    xyz[2] += extents.z;
    Quaternion orientation =
        Quaternion::FromYawPitchRoll(::Vector3::ToAngle(reinterpret_cast<const ::Vector3 &>(dir)),
                                     ::Vector3::Elevation(reinterpret_cast<const ::Vector3 *>(&dir)), 0.0f);
    NxMat33 rotation;
    {
        NxQuat q;
        rotation.fromQuat(*static_cast<NxQuat *>(ToNxQuat(&q, &orientation)));
    }
    NxBox box(ToNxVec3(&center.x), ToNxVec3(&extents.x), rotation);
    NxGroupsMask filter;
    filter.bits0 = mask;
    filter.bits1 = 0;
    filter.bits2 = 0;
    filter.bits3 = 0;
    report.entities.Clear(false);
    PushFilter(true, filter, filter);
    PushFilterOps(0, 0, 0);
    unsigned int n = report.entities.InlineSize();
    nxScene->linearOBBSweep(box, ToNxVec3(&SweepCapsuleMotion(start, end, Math::Vector4f()).x),
                            NX_SF_STATICS | NX_SF_DYNAMICS | NX_SF_ALL_HITS, 0, n, 0, &report, 0xffffffff, &filter);
    PopFilterOps();
    PopFilter();
    NxSweepQueryHit *finish;
    NxSweepQueryHit *begin;
    report.entities.GetRange(&begin, &finish);
    while (begin != finish)
    {
        if (begin->hitShape->userData)
        {
            Math::CollisionOutputParameter e;
            NxActor *actor = &begin->hitShape->getActor();
            PhysicsActor *owner = GetActorOwner(actor);
            if (owner)
            {
                e.ownerSimulatable = owner->GetOwnerSimulatable();
                e.writtenFields |= 8;
            }
            SetHitPoint(&e, ToNxVec3(begin->point));
            SetHitNormal(&e, ToNxVec3(begin->normal));
            e.collisionMask = mask;
            e.writtenFields |= 4;
            e.objectId = GetActorObjectId(actor);
            e.writtenFields |= 16;
            e.roomId = GetActorRoomId(actor);
            e.soundMaterial = GetActorSoundMaterial(actor);
            static_cast<ECBase::ECDynArray<Math::CollisionOutputParameter> *>(hitsPtr)->push_back(e);
        }
        ++begin;
    }
    return static_cast<ECBase::ECDynArray<Math::CollisionOutputParameter> *>(hitsPtr)->InlineSize() > 0;
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

// folded in the exe with Stub::NoOp (0x005BDCF0)
__declspec(noinline) void Physics::PhysicsScene::PostFetchResults()
{
}

// Folded with Core::VectorReserveIfLarger<unsigned int> (0x004572A0).
template void ECBase::ECDynArray<const char *>::ReserveIfAboveSize(unsigned int);
