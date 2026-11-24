void __cdecl operator delete(void*) throw();
#include "Physics/MaterialPrototype.h"  // verified class header (tools/adopt.py)
#include "Physics/PhysicsObject.h"  // verified class header (tools/adopt.py)
#ifndef WIN32
#define WIN32
#endif
#define NxMat34 DAO_Excluded_NxMat34
#include <NxMat34.h>
#undef NxMat34
#include "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h"
#include <NxPhysics.h>
#include <NxControllerManager.h>
#include "Multithreading/Mutex.h"
#include "Physics/IPhysicsScene.h"

namespace Physics { inline IPhysicsScene::~IPhysicsScene() {} }
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace SceneStorage {

template<class T> class vector {
public:
    int proxy; T* first; T* last; T* limit;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    __forceinline unsigned size() const { return first == 0 ? 0 : last-first; }
    __forceinline bool empty() const { return size()==0; }
    class iterator {
    public:
        const vector* owner;
        T* ptr;
        __forceinline iterator(T* p,const vector* v) {
            if (!(v!=0 && v->first<=p && p<=v->last)) _invalid_parameter_noinfo();
            owner=v; ptr=p;
        }
        __forceinline T& operator*() const {
            if (!owner) _invalid_parameter_noinfo();
            if (!(ptr<owner->last)) _invalid_parameter_noinfo();
            return *ptr;
        }
        __forceinline iterator& operator+=(int n) {
            if (!owner) _invalid_parameter_noinfo();
            if (!(ptr+n<=owner->last && ptr+n>=owner->first)) _invalid_parameter_noinfo();
            ptr+=n; return *this;
        }
        __forceinline iterator operator-(int n) const { iterator t=*this; return t+=-n; }
    };
    __forceinline iterator begin() { return iterator(first,this); }
    __forceinline iterator end() { return iterator(last,this); }
    __forceinline T& front() { return *begin(); }
    __forceinline T& back() { return *(end()-1); }

};
template<> class vector<bool> {
public:
    unsigned unk0;
    struct WordStorage {
        unsigned proxy; unsigned* first; unsigned* last; unsigned* limit;
        ~WordStorage() { if(first) ::operator delete(first); first=0; last=0; limit=0; }
    } words;
    ~vector() { unk0=0; }
};
template<class K,class V> class map { public: int pad[11]; ~map(); };
template<class T> class list { public: int pad[4]; ~list(); };
}
namespace stdext {
template<class K,class V> class hash_map {
public:
    struct Node { Node* next; Node* prev; };
    int unk0;
    struct ListStorage {
        int proxy; Node* head; unsigned count;
        ~ListStorage() {
            Node* p=head->next;
            head->next=head; head->prev=head; count=0;
            while(p!=head) { Node* next=p->next; ::operator delete(p); p=next; }
            ::operator delete(head); head=0;
        }
    } entries;
    struct BucketStorage {
        int proxy; void* first; void* last; void* limit;
        ~BucketStorage() {
            if(first) ::operator delete(first);
            first=0; last=0; limit=0;
        }
    } buckets;
    int unk20[4];
    ~hash_map() {}

};
}
namespace SceneStorage {
template<class T> class SceneArray : public vector<T> {
public:
    __forceinline T* Begin() { if (!this->empty()) return &this->front(); return 0; }
    __forceinline T* End() { if (!this->empty()) return &this->back()+1; return 0; }
};
}
namespace Physics {
PhysicsObject* __cdecl GetActorOwner(NxActor*);
void __cdecl DestroyActorUserRecord(NxActor*);
void __cdecl DestroyShapeUserRecord(NxShape*);

class PhysicsContactReport : public NxUserContactReport {
public:
    virtual void onContactNotify(NxContactPair&,NxU32);
    virtual ~PhysicsContactReport();
    SceneStorage::vector<void*> contacts;
};
class PhysicsScene : public IPhysicsScene {
public:
    virtual void Step();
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

    void ProcessQueuedObjectReleases();
    void ProcessQueuedClothReleases();
    void ProcessQueuedControllerReleases();
    void ReleaseStaticActors();
    void ReleaseStaticSecondaryObjects();


    Multithreading::Mutex mutex; // +4
    NxScene* nxScene; // +24
    NxControllerManager* controllerManager;
    int unk2C;
    SceneStorage::map<ECBase::ECString,void*> map30;
    stdext::hash_map<unsigned,MaterialPrototype*> idMap; // +5c
    SceneStorage::SceneArray<void*> vec8c;
    SceneStorage::SceneArray<MaterialPrototype*> vec9c;
    int unkAC;
    PhysicsContactReport contactReport;
    class PhysicsTriggerReport : public NxUserTriggerReport {
    public: virtual void onTrigger(NxShape&,NxShape&,NxTriggerFlag); int pad[3];
    } triggerReport;
    SceneStorage::list<void*> dynamicActors;
    SceneStorage::vector<void*> loadedActors, meshes, deferred, objectQueue, clothQueue, controllerReleaseQueue;
    SceneStorage::vector<bool> unk144;
    SceneStorage::vector<void*> unk158, unk168, filterOps;
    int unk188;
    unsigned unk18C;
    struct FilterMask { int x[4]; ~FilterMask() {} }* unk190;
    unsigned unk194;
    struct FilterOp { int x[3]; ~FilterOp() {} }* unk198;
};
}
// FUNCTION: 0x0082D410
Physics::PhysicsScene::~PhysicsScene() {
    ReleaseAllMaterials();
    for(MaterialPrototype** cur=vec9c.Begin();cur!=vec9c.End();++cur) {
        MaterialPrototype* p=*cur;
        if(p) { p->~MaterialPrototype(); ::operator delete(p); }
    }
    ProcessQueuedObjectReleases();
    ProcessQueuedClothReleases();
    ProcessQueuedControllerReleases();
    ReleaseStaticActors();
    ReleaseStaticSecondaryObjects();
    while(nxScene->getNbActors()>0) {
        NxActor* actor=nxScene->getActors()[0];
        unsigned n=actor->getNbShapes();
        NxShape*const* shapes=actor->getShapes();
        for(unsigned i=0;i<n;++i) DestroyShapeUserRecord(shapes[i]);
        PhysicsObject* owner=GetActorOwner(actor);
        if(owner) delete owner;
        else { DestroyActorUserRecord(actor); nxScene->releaseActor(*actor); }
    }
    NxReleaseControllerManager(controllerManager);
    nxScene->getPhysicsSDK().releaseScene(*nxScene);
    if(unk190) { delete[] unk190; unk190=0; }
    if(unk198) { delete[] unk198; unk198=0; }
    unk18C=0;
    unk194=0;
}

