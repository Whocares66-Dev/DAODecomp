#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
#ifndef WIN32
#define WIN32
#endif
#define NxMat34 DAO_Excluded_NxMat34
#include <NxMat34.h>
#undef NxMat34
#include "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h"
#include <NxPhysics.h>
#include <StdWString.h>
namespace std {
template<class K, class V> struct map {
    int pad[11];
    V& operator[](const K& key);
    unsigned int erase(const K& key);
};
}

namespace stdext {
template<class K, class V> struct hash_map {
    int pad[12];
    __declspec(noinline) unsigned int erase(const K& key) { pad[0] = (int)key; return (unsigned int)pad[1]; }
};
}

class Core { public: template<class T> void VectorRemoveValue(T value); };

namespace Physics {
class PhysicsManager {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual bool Lock(bool wait);
    virtual void Unlock();
    static PhysicsManager* Get();
};

class PhysicsScene {
public:
    virtual void Step();
    virtual ~PhysicsScene();
    virtual void CreatePhysicsObject();
    virtual void CreateTrigger();
    virtual void CreateController();
    virtual void RaycastClosestSegment();
    virtual void RaycastClosestSegmentMasked();
    virtual void RaycastAllSegment();
    virtual void RaycastClosestRay();
    virtual void RaycastAllRay();
    virtual void RaycastAnySegment();
    virtual void RaycastAnyRay();
    virtual void RaycastActor();
    virtual void OverlapSphere();
    virtual void OverlapCapsule();
    virtual void OverlapBox();
    virtual void SweepCapsule();
    virtual void SweepBox();
    virtual void CreateMaterial();
    virtual void ReleaseMaterial(void* name);
    virtual void ReleaseMaterialAndPrototype();
    virtual void ReleaseAllMaterials();
    virtual void EnableSimulation();
    virtual void DisableSimulation();
    virtual bool IsSimulationEnabled();
    virtual void Pause();
    virtual void Resume();
    virtual void SetTriggerReport();
    virtual bool vfunction28();
    virtual void vfunction29(bool value);
    virtual void SetMuteActorPoseErrors(bool value);
    virtual void GetPromoteStaticToKinematic();
    virtual void SetPromoteStaticToKinematic(bool value);
    virtual void GetContacts();
    virtual void GetFilteredContacts(void* out);
    virtual void LoadEnvStatPhys();
    virtual void SaveStaticPhysics();
    virtual void LoadStaticPhysics();
    virtual bool IsStaticPhysicsLoaded();

    Multithreading::Mutex mutex;                 // +0x04
    NxScene* unk24;                         // +0x24
    int pad28[2];
    std::map<ECBase::ECString, unsigned int> materials;     // +0x30
    stdext::hash_map<unsigned int, int> handles; // +0x5c
    Core vec8c;                       // +0x8c
};
}

// FUNCTION: 0x0082D800
namespace Physics {
void PhysicsScene::ReleaseMaterial(void* name)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    std::map<ECBase::ECString, unsigned int>& m = materials;
    ECBase::ECString* key = (ECBase::ECString*)(void* volatile&)name;
    unsigned int handle = m[*key];
    name = unk24->getMaterialFromIndex((NxMaterialIndex)handle);
    mutex.Lock(-1);
    PhysicsManager::Get()->Lock(true);
    unk24->releaseMaterial(*(NxMaterial*)name);
    PhysicsManager::Get()->Unlock();
    mutex.Unlock();
    m.erase(*key);
    vec8c.VectorRemoveValue<void*>((void*)&name);
    handles.erase(handle);
}
}
