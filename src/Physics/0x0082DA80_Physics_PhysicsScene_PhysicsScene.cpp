#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "../../Foundation/include/NxMat34.h")
#pragma include_alias(<NxMat34.h>, <../../Foundation/include/NxMat34.h>)
#include <NxPhysics.h>
#include <NxController.h>
#include <NxControllerManager.h>
#include <new>
#include "WStringMap.h"

#include "Physics/PhysicsActorPairFiltering.h"
#include "Physics/IPhysicsScene.h"
#include "Multithreading/Mutex.h"
#define std MaterialStd
#include "Physics/MaterialPrototype.h"
#undef std

struct Elem36;
namespace std { template<class T> struct list { void* unk0; void* head; int size; void* _Buynode(); list() { head=_Buynode(); size=0; } ~list(); }; }
namespace stdext { struct ListCursor { void* list; void* node; }; struct Member10 { int pad[4]; void _Construct_n(int,ListCursor*); }; }
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector { public: int alloc; T* first; T* last; T* end; vector(int); ~vector(); void insert(void*,void*,void*,void*);
 __forceinline unsigned size() const { return first == 0 ? 0 : last-first; }
 __forceinline unsigned capacity() const { return first == 0 ? 0 : end-first; }
 __forceinline void push_back(const T& value) { if (size()<capacity()) { T* dest=last; *dest=value; last=dest+1; } else { T* pos=last; if(first>pos) _invalid_parameter_noinfo(); struct { void* a; void* b; } it; insert(&it,this,pos,(void*)&value); } } };
template<> class vector<bool> { public: int a,b,c,d,e; vector(): a(0),c(0),d(0),e(0) {} ~vector(); };
}
namespace stdext {
template<class T> struct hash_compare { std::less<T> comp; hash_compare() : comp() {} };
template<class K,class V> struct _Hmap_traits { typedef hash_compare<K> key_compare; typedef std::allocator<V> allocator_type; };
template<class Traits> class _Hash { public: int unk0; std::list<Elem36> unk4; Member10 unk10; int unk20,unk24; _Hash(const typename Traits::key_compare&, const typename Traits::allocator_type&); ~_Hash(); };
template<class K,class V> class hash_map : public _Hash<_Hmap_traits<K,V> > { public: int a,b; hash_map() : _Hash<_Hmap_traits<K,V> >(hash_compare<K>(),std::allocator<V>()),a(0),b(0) {} ~hash_map(); };
}
template<class Traits> stdext::_Hash<Traits>::_Hash(const typename Traits::key_compare&, const typename Traits::allocator_type&) {
 ListCursor c; c.node=unk4.head; c.list=&unk4; unk10._Construct_n(9,&c); unk20=1; unk24=1;
}
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class set { int pad[4]; public: set(void*); ~set(); };
}

namespace Physics {
struct FilterOp { int a,b,c; };
class PhysicsContactReport : public NxUserContactReport { public: int pad[4]; PhysicsContactReport(); ~PhysicsContactReport(); void onContactNotify(NxContactPair&,NxU32); };
class PhysicsTriggerReport : public NxUserTriggerReport { public: int pad; PhysicsTriggerReport(); ~PhysicsTriggerReport(); void onTrigger(NxShape&,NxShape&,NxTriggerFlag); };

class PhysicsAllocator : public NxUserAllocator { public: static PhysicsAllocator* Get() { static PhysicsAllocator s_instance; return &s_instance; } virtual ~PhysicsAllocator(); virtual void* malloc(NxU32); virtual void* mallocDEBUG(NxU32,const char*,int); virtual void* realloc(void*,NxU32); virtual void free(void*); };
}
namespace Physics {

class PhysicsWorld;

class PhysicsScene : public IPhysicsScene { public:
 virtual ~PhysicsScene();
 virtual PhysicsObject* CreatePhysicsObject(const float* position, void* owner);
 virtual PhysicsTrigger* CreateTrigger(int a, int b);
 virtual PhysicsController* CreateController(PhysicsControllerDesc* desc);
 virtual bool RaycastClosestSegment(RaycastResult* out, const float* origin, const float* end, unsigned filter, bool flag);
 virtual bool RaycastClosestSegmentMasked(void* out, const float* start, const float* end, unsigned mask, unsigned filter, bool masked);
 virtual void RaycastAllSegment(void* hits, const float* origin, const float* end, unsigned mask, int p5, bool p6);
 virtual bool RaycastClosestRay(RaycastResult* out, const float* origin, const float* dir, unsigned hitMask, unsigned flag);
 virtual void RaycastAllRay(void* hits, const float* origin, const float* dir, unsigned mask, int p5);
 virtual bool RaycastAnySegment(const float* origin, const float* end, unsigned int hitMask, bool flag);
 virtual bool RaycastAnyRay(const float* origin, const float* dir, unsigned int hitMask, bool flag);
 virtual bool RaycastActor(RaycastResult* out, void* object, const float* origin, const float* dir, unsigned mask);
 virtual bool OverlapSphere(void* hits, const float* center, float radius, unsigned mask, void* filter);
 virtual bool OverlapCapsule(const float* p0, const float* p1, float radius, unsigned mask, void* hits, void* filter);
 virtual void OverlapBox();
 virtual void SweepCapsule();
 virtual void SweepBox();
 virtual unsigned CreateMaterial(MaterialPrototype* prototype);
 virtual void ReleaseMaterial(void* name);
 virtual void ReleaseMaterialAndPrototype(void* name);
 virtual void ReleaseAllMaterials();
 virtual void EnableSimulation();
 virtual void DisableSimulation();
 virtual bool IsSimulationEnabled();
 virtual void Pause();
 virtual void Resume();
 virtual void SetTriggerReport(int value);
 virtual bool vfunction28();
 virtual void vfunction29(bool value);
 virtual void SetMuteActorPoseErrors(bool value);
 virtual bool GetPromoteStaticToKinematic();
 virtual void SetPromoteStaticToKinematic(bool value);
 virtual void GetContacts(void* filter, void* out);
 virtual void GetFilteredContacts(void* out);
 virtual void LoadEnvStatPhys(Gff4::StructReader* in);
 virtual void SaveStaticPhysics();
 virtual bool LoadStaticPhysics(void* data, bool flag);
 virtual bool IsStaticPhysicsLoaded();
 virtual void Step();
 Multithreading::Mutex mutex; NxScene* nxScene; NxControllerManager* controllerManager; PhysicsWorld* world; WStringMap<void*> map30;
 stdext::hash_map<unsigned,MaterialPrototype*> idMap; std::vector<NxMaterial*> materials; std::vector<MaterialPrototype*> materialPrototypes; bool unkAC, unkAD; char padAE[2];
 PhysicsContactReport contactReport; PhysicsTriggerReport triggerReport; float unkCC; bool unkD0; char padD1[3];
 std::set<void*> dynamicActors; std::vector<NxActor*> loadedActors;
 std::vector<NxTriangleMesh*> meshes;
 std::vector<class IPhysicsVariableSet*> variableSets;
 std::vector<class PhysicsActor*> objectQueue;
 std::vector<class PhysicsCloth*> clothQueue;
 std::vector<class PhysicsController*> controllerReleaseQueue;
 std::vector<bool> filterValues; std::vector<NxGroupsMask> filterMasks0, filterMasks1; std::vector<FilterOp> filterOps;
 bool muteActorPoseErrors,unk189,unk18A,unk18B; unsigned unk18C; NxGroupsMask* unk190; unsigned unk194; FilterOp* unk198;
 static PhysicsActorPairFiltering s_actorPairFiltering;
 static float s_maxTimestep; static int s_maxIterations; static bool s_accumulateTimeSteps;
 PhysicsScene(NxScene*,PhysicsWorld*,bool); void PushFilter(bool, const NxGroupsMask&, const NxGroupsMask&); void PushFilterOps(int,int,int);
};

}
// The CRT registers the filter's destructor at startup. Its vptr is already
// present in the data image before any PhysicsScene is constructed.
Physics::PhysicsActorPairFiltering Physics::PhysicsScene::s_actorPairFiltering;

// FUNCTION: 0x0082DA80
Physics::PhysicsScene::PhysicsScene(NxScene* scene, PhysicsWorld* owner, bool enabled)
    : mutex(true, 7), nxScene(scene), world(owner), map30(0),
      materials(0), materialPrototypes(0), unkAC(enabled), unkAD(false),
      unkCC(0.0f), unkD0(false), dynamicActors(0), loadedActors(0), meshes(0),
      variableSets(0), objectQueue(0), clothQueue(0), controllerReleaseQueue(0),
      filterMasks0(0), filterMasks1(0), filterOps(0), muteActorPoseErrors(false),
      unk189(false), unk18A(false), unk18B(false), unk18C(0), unk190(0),
      unk194(0), unk198(0)
{
    controllerManager = NxCreateControllerManager(PhysicsAllocator::Get());
    nxScene->setUserContactReport(&contactReport);
    nxScene->setUserTriggerReport(&triggerReport);
    nxScene->setUserActorPairFiltering(&s_actorPairFiltering);
    nxScene->userData = this;

    for (int group = 0; group < 32; ++group) {
        for (int other = 0; other < 32; ++other) {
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
        MaterialPrototype* __restrict prototype = new MaterialPrototype;
        prototype->unk0 = 0.5f;
        prototype->unk4 = 0.5f;
        prototype->unk8 = 0.7f;
        MaterialPrototype* const storedMaterial = prototype;
        prototype->name.Assign(L"DefaultTest");
        __assume(storedMaterial == prototype);
        materialPrototypes.push_back(storedMaterial);
        CreateMaterial(prototype);
    }

    nxScene->setTiming(s_maxTimestep, s_maxIterations,
                       (NxTimeStepMethod)(s_accumulateTimeSteps == 1));
    NxGroupsMask mask;
    mask.bits0 = 0;
    mask.bits1 = 0;
    mask.bits2 = 0;
    mask.bits3 = 0;
    PushFilter(false, mask, mask);
    PushFilterOps(NX_FILTEROP_AND, NX_FILTEROP_AND, NX_FILTEROP_AND);
}
