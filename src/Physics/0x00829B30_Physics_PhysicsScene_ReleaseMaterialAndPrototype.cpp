#ifndef WIN32
#define WIN32
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#define NxMat34 DAO_Excluded_NxMat34
#include <NxMat34.h>
#undef NxMat34
#include "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h"
#include <NxPhysics.h>

#include "Multithreading/Mutex.h"
#include "Multithreading/ScopedLock.h"
#include "Physics/IPhysicsScene.h"

namespace std {
class wstring;
template<class K, class V> struct map {
    V& operator[](void* key);
    unsigned int erase(void* key);
    char pad[0x2c];
};
}

class Core {
public:
    template<class T> void VectorRemoveValue(T value);
    char pad[0x20];
};

namespace stdext {
template<class K, class V> class hash_map {
public:
    void erase(const K& key);
    char pad[0x30];
};
}

namespace Physics {
// ECX carries the table; EDX is unused by the callee. The key is passed on the stack.
void __fastcall EraseAndDeleteMaterialRecord(stdext::hash_map<int,int>* table, const int* unused, const int& key);
class PhysicsManager {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual bool Lock(bool wait);
    virtual void Unlock();
    static PhysicsManager* Get();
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
    Multithreading::Mutex mutex;              // +0x04
    NxScene* __restrict nxScene;              // +0x24
    char pad1[8];
    std::map<std::wstring, int> nameMap;      // +0x30
    stdext::hash_map<int, int> materials;                  // +0x5c
    Core ptrs;                     // +0x8c
};
}

// FUNCTION: 0x00829B30
void Physics::PhysicsScene::ReleaseMaterialAndPrototype(void* name)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    std::map<std::wstring, int>& names = nameMap;
    void* key = *(void* volatile*)&name;
    int handle = names[key];
    NxScene* __restrict scene = nxScene;
    name = scene->getMaterialFromIndex((NxMaterialIndex)handle);
    mutex.Lock(-1);
    PhysicsManager::Get()->Lock(true);
    nxScene->releaseMaterial(*(NxMaterial*)name);
    PhysicsManager::Get()->Unlock();
    mutex.Unlock();
    nameMap.erase(key);
    ptrs.VectorRemoveValue<void*>((void*)&name);
    EraseAndDeleteMaterialRecord(&materials, &handle, handle);
}
