#include <string.h>
#include "Physics/ActorUserRecord.h"  // verified class header (tools/adopt.py)


#ifndef WIN32
#define WIN32
#endif
#define NxMat34 DAO_UnusedNxMat34
#include <NxMat34.h>
#undef NxMat34
#include <NxPhysics.h>

namespace Physics { class PhysicsScene; }

namespace Physics {
class UserDataEncoder {
public:
    UserDataEncoder(int count, Physics::PhysicsScene* scene);
    ~UserDataEncoder();
    int pad0[0x12];
};

// Retain the serialized array cookie and nontrivial destruction while using
// the verified record's fields and constructor.
namespace StaticPhysicsStorage {
class ActorUserRecord : public Physics::ActorUserRecord {
public:
    ~ActorUserRecord() {}
};
}

class ShapeUserRecord {
public:
    ShapeUserRecord();
    ~ShapeUserRecord() {}
    char pad0[0xc];
};

}
namespace NXU {
void* loadCollection(const char* name, unsigned int flag, void* data, unsigned int size);
bool instantiateCollection(void* coll, void* data, NxScene* ctx, int zero, Physics::UserDataEncoder* enc);
void releaseCollection(void* coll);
void releasePersistentMemory();
}

namespace Physics {
class PhysicsScene {
public:
    virtual ~PhysicsScene();
    virtual class PhysicsObject* CreatePhysicsObject(int a, void* owner);
    virtual class PhysicsTrigger* CreateTrigger(int a, int b);
    virtual void CreateController();
    virtual void RaycastClosestSegment();
    virtual void RaycastClosestSegmentMasked();
    virtual void RaycastAllSegment();
    virtual void RaycastClosestRay();
    virtual void RaycastAllRay(int p1, float* origin, float* dir, unsigned p4, int p5);
    virtual void RaycastAnySegment();
    virtual bool RaycastAnyRay(float* origin, float* dir, unsigned int hitMask, bool flag);
    virtual void RaycastActor();
    virtual void OverlapSphere();
    virtual void OverlapCapsule();
    virtual void OverlapBox();
    virtual void SweepCapsule();
    virtual void SweepBox();
    virtual void CreateMaterial();
    virtual void ReleaseMaterial();
    virtual void ReleaseMaterialAndPrototype();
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
    virtual void GetPromoteStaticToKinematic();
    virtual void SetPromoteStaticToKinematic(bool value);
    virtual void GetContacts();
    virtual void GetFilteredContacts(void* out);
    virtual void LoadEnvStatPhys();
    virtual void SaveStaticPhysics();
    virtual bool LoadStaticPhysics(void* data, bool flag);
    virtual bool IsStaticPhysicsLoaded();
    virtual void Step();

    char pad0[0x20];
    NxScene* nxScene;
    char pad1[0x163];
    bool unk18b;
    char pad2[4];
    ActorUserRecord* unk190;
    char pad3[4];
    ShapeUserRecord* unk198;

    void ReleaseStaticActors();
    void ReleaseStaticSecondaryObjects();
};
}

// FUNCTION: 0x0082B990
bool Physics::PhysicsScene::LoadStaticPhysics(void* data, bool flag)
{
    char* cur = (char*)data;
    bool result = false;
    if (cur != 0) {
        cur += 4;
        int size = *(int*)cur;
        cur += 4;
        data = &nxScene->getPhysicsSDK();
        void* coll = NXU::loadCollection("Static Physics", flag ? 1U : 0U, cur, size);
        cur += size;
        unsigned int count = *(unsigned int*)cur;
        cur += 4;
        if (count != 0) {
            ActorUserRecord* a = new StaticPhysicsStorage::ActorUserRecord[count];
            unk190 = a;
            if (a) memcpy(a, cur, count * 16);
        }
        cur += count * 16;
        unsigned int count2 = *(unsigned int*)cur;
        cur += 4;
        if (count2 != 0) {
            ShapeUserRecord* s = new ShapeUserRecord[count2];
            unk198 = s;
            if (s) memcpy(s, cur, count2 * 12);
        }
        ReleaseStaticSecondaryObjects();
        ReleaseStaticActors();
        if (coll != 0) {
            UserDataEncoder enc(6000, this);
            if (NXU::instantiateCollection(coll, data, nxScene, 0, &enc)) {
                NXU::releaseCollection(coll);
                NXU::releasePersistentMemory();
                unk18b = true;
                result = true;
            }
        }
        if (!result) {
        ReleaseStaticActors();
        ReleaseStaticSecondaryObjects();
        if (unk190 != 0) {
            delete[] static_cast<StaticPhysicsStorage::ActorUserRecord*>(unk190);
            unk190 = 0;
        }
        if (unk198 != 0) {
            delete[] unk198;
            unk198 = 0;
        }
        }
    }
    return result;
}
