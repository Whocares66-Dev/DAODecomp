#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <windows.h>

#include <Multithreading/ScopedLock.h>
#include <Multithreading/Mutex.h>

struct Vec3 { float x, y, z; };

namespace ECBase {
class ECString {
public:
    int pad[4];
    bool EqualsNoCase(const wchar_t* s);
};
}

namespace std {
class wstring;
template<class K, class V> class map {
public:
    int pad[11];
    V* operator[](const void* key);
};

template<class T> class vector {
public:
    int pad[7];
    void push_back(const T& v);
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

class MaterialPrototype {
public:
    float f0, f1, f2, f3, f4;
    char pad14[0x0c];
    float pos0, pos1, pos2;
    char pad2c[8];
    int enumA;
    int enumB;
    ECBase::ECString name;
    int IsAnisotropic();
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
    desc.dynamicFriction = prototype->f0;
    desc.staticFriction = prototype->f1;
    desc.restitution = prototype->f2;
    desc.dynamicFrictionV = prototype->f3;
    desc.staticFrictionV = prototype->f4;
    desc.dirOfAnisotropy = ToNxVec3(*(Vec3*)&prototype->pos0);
    desc.flags = prototype->IsAnisotropic();
    desc.frictionCombineMode = (NxCombineMode)ToNxEnum(&prototype->enumA);
    desc.restitutionCombineMode = (NxCombineMode)ToNxEnum(&prototype->enumB);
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

