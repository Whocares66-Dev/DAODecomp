#define NOMINMAX
#ifndef WIN32
#define WIN32
#endif
#include "ECBase/ECString.h"
#include <vector>

// Isolate the legacy string declarations embedded in MaterialPrototype.h.
// Resolve its name member to the verified ECString within namespace Physics.
namespace Physics { namespace MaterialHeaderStrings = ::ECBase; }
#define std MaterialHeaderStd
#define ECBase MaterialHeaderStrings
#include "Physics/MaterialPrototype.h"
#undef ECBase
#undef std

#pragma include_alias("NxMat34.h", "../../Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include <windows.h>

#include <Multithreading/ScopedLock.h>
#include <Multithreading/Mutex.h>

struct Vec3 { float x, y, z; };

namespace std {
template<> void vector<NxMaterial*>::push_back(NxMaterial* const&);
template<class K, class V> class map {
public:
    int pad[11];
    V* operator[](const void* key);
};

}

namespace stdext {
template<class K, class V> class hash_map {
public:
    int pad[12];
    V* operator[](const void* key);
};
}

namespace Physics {

class PhysicsManager {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual bool Lock(bool wait);
    virtual void Unlock();
    static PhysicsManager* Get();
};



int __cdecl ToNxEnum(int* mode);
NxVec3 __cdecl ToNxVec3(const Vec3& src);

class PhysicsScene {
public:
    virtual void Step();
    virtual ~PhysicsScene();
    virtual void CreatePhysicsObject();
    virtual class PhysicsTrigger* CreateTrigger(int a, int b);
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
    virtual unsigned int CreateMaterial(MaterialPrototype* param);
    virtual void ReleaseMaterial();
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
    Multithreading::Mutex mutex;
    NxScene* unk24;
    char pad28[8];
    std::map<std::wstring, unsigned int> nameMap;
    stdext::hash_map<unsigned int, MaterialPrototype*> idMap;
    std::vector<NxMaterial*> ids;
    char idsLayoutPadding[28 - sizeof(std::vector<NxMaterial*>)];
    char pad_end[0xe0];
};

}

// FUNCTION: 0x0082D0B0
unsigned int Physics::PhysicsScene::CreateMaterial(MaterialPrototype* param)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    MaterialPrototype* __restrict prototype = param;
    ECBase::ECString* name = &prototype->name;
    if (name->EqualsNoCase(L"BADNAME")) {
        return 0;
    }
    NxMaterialDesc desc;
    desc.dynamicFriction = prototype->unk0;
    desc.staticFriction = prototype->unk4;
    desc.restitution = prototype->unk8;
    desc.dynamicFrictionV = prototype->unkC;
    desc.staticFrictionV = prototype->unk10;
    desc.dirOfAnisotropy = ToNxVec3(*(Vec3*)&prototype->unk20);
    desc.flags = prototype->IsAnisotropic();
    desc.frictionCombineMode = (NxCombineMode)ToNxEnum((int*)&prototype->unk34);
    desc.restitutionCombineMode = (NxCombineMode)ToNxEnum((int*)&prototype->unk38);
    mutex.Lock(-1);
    Physics::PhysicsManager::Get()->Lock(true);
    NxMaterial* obj = unk24->createMaterial(desc);
    param = (MaterialPrototype*)obj;
    Physics::PhysicsManager::Get()->Unlock();
    mutex.Unlock();
    ids.push_back((NxMaterial*&)param);
    unsigned int& key = (unsigned int&)param;
    key = obj->getMaterialIndex();
    unsigned int id = (unsigned short)key;
    key = id;
    *idMap[&param] = prototype;
    *nameMap[name] = id;
    return id;
}

