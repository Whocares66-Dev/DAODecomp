#pragma once
// Physics::PhysicsScene, from its vftable 0x00B272D4 (39 slots; RTTI: PhysicsScene : IPhysicsScene, single
// inheritance) and its constructor 0x0082DA80 (0x19C bytes). Slots 0-37 override IPhysicsScene's (see
// Physics/IPhysicsScene.h for each slot's evidence); slot 38 is Step 0x0082D7F0 (Simulate, then a tail jump to
// FetchResults). Fields: the mutex at +4 (Multithreading::Mutex, 0x20 bytes: the scope locks of CreateController and
// Lock), the PhysX scene +0x24, its controller manager +0x28, the owning world +0x2C; the flags are read by the small
// accessor slots. The containers between +0x30 and +0x188 (a WStringMap, a hash_map, std::vectors and a std::set, in
// the constructor's order) are not declared yet: the scene's own units still carry their container views.
#include "Physics/IPhysicsScene.h"
#include "Multithreading/Mutex.h"
class NxScene;
class NxCloth;
class NxControllerManager;
class NxGroupsMask;
namespace Physics {
class PhysicsActor;
class PhysicsCloth;
class PhysicsWorld;
class PhysicsScene : public IPhysicsScene {
public:
    virtual ~PhysicsScene();  // slot 0, 0x0082D410 (deleting 0x0082DE90)
    virtual PhysicsObject* CreatePhysicsObject(const float* position, void* owner);  // slot 1, 0x0082C400
    virtual PhysicsTrigger* CreateTrigger(int a, int b);  // slot 2, 0x00821AD0
    virtual PhysicsController* CreateController(PhysicsControllerDesc* desc);  // slot 3, 0x00821B40
    virtual bool RaycastClosestSegment(RaycastResult* out, const float* origin, const float* end, unsigned filter, bool flag);  // slot 4, 0x0082DEB0
    virtual bool RaycastClosestSegmentMasked(void* out, const float* start, const float* end, unsigned mask, unsigned filter, bool masked);  // slot 5, 0x0082E1C0
    virtual void RaycastAllSegment(void* hits, const float* origin, const float* end, unsigned mask, int p5, bool p6);  // slot 6, 0x0082E420
    virtual bool RaycastClosestRay(RaycastResult* out, const float* origin, const float* dir, unsigned hitMask, unsigned flag);  // slot 7, 0x0082E620
    virtual void RaycastAllRay(void* hits, const float* origin, const float* dir, unsigned mask, int p5);  // slot 8, 0x0082E830
    virtual bool RaycastAnySegment(const float* origin, const float* end, unsigned int hitMask, bool flag);  // slot 9, 0x00821120
    virtual bool RaycastAnyRay(const float* origin, const float* dir, unsigned int hitMask, bool flag);  // slot 10, 0x008212F0
    virtual bool RaycastActor(RaycastResult* out, void* object, const float* origin, const float* dir, unsigned mask);  // slot 11, 0x00822210
    virtual bool OverlapSphere(void* hits, const float* center, float radius, unsigned mask, void* filter);  // slot 12, 0x0082E980
    virtual bool OverlapCapsule(const float* p0, const float* p1, float radius, unsigned mask, void* hits, void* filter);  // slot 13, 0x0082EC20
    virtual void OverlapBox();  // slot 14, 0x0082F0D0, not yet matched
    virtual void SweepCapsule();  // slot 15, 0x0082F600, not yet matched
    virtual void SweepBox();  // slot 16, 0x0082FA20, not yet matched
    virtual unsigned CreateMaterial(MaterialPrototype* prototype);  // slot 17, 0x0082D0B0
    virtual void ReleaseMaterial(void* name);  // slot 18, 0x0082D800
    virtual void ReleaseMaterialAndPrototype(void* name);  // slot 19, 0x00829B30
    virtual void ReleaseAllMaterials();  // slot 20, 0x0082D270
    virtual void EnableSimulation();  // slot 21, 0x0082D7B0
    virtual void DisableSimulation();  // slot 22, 0x0082D7C0
    virtual bool IsSimulationEnabled();  // slot 23, 0x0082D7D0
    virtual void Pause();  // slot 24, 0x00821030
    virtual void Resume();  // slot 25, 0x00821040
    virtual void SetTriggerReport(int value);  // slot 26, 0x008224F0
    virtual bool vfunction28();  // slot 27, 0x00821000
    virtual void vfunction29(bool value);  // slot 28, 0x00821010
    virtual void SetMuteActorPoseErrors(bool value);  // slot 29, 0x00821020
    virtual bool GetPromoteStaticToKinematic();  // slot 30, 0x00821050
    virtual void SetPromoteStaticToKinematic(bool value);  // slot 31, 0x00821060
    virtual void GetContacts(void* filter, void* out);  // slot 32, 0x00826CD0
    virtual void GetFilteredContacts(void* out);  // slot 33, 0x00826E60
    virtual void LoadEnvStatPhys(Gff4::StructReader* in);  // slot 34, 0x00822B10
    virtual void SaveStaticPhysics();  // slot 35, 0x0082A830, not yet matched (ret 0x10)
    virtual bool LoadStaticPhysics(void* data, bool flag);  // slot 36, 0x0082B990
    virtual bool IsStaticPhysicsLoaded();  // slot 37, 0x0082D7E0
    virtual void Step();  // slot 38, 0x0082D7F0

    PhysicsScene(NxScene* scene, PhysicsWorld* world, bool enabled);  // 0x0082DA80
    void Lock(bool wait);  // 0x00819900
    void Simulate();  // 0x0082CCC0
    void FetchResults();  // 0x00822E20
    void SetClothParameter(NxCloth* nxCloth, float value, int parameter);  // 0x0082C860
    void QueueObjectRelease(void* object);  // 0x00829C30
    void QueueObjectRelease(PhysicsActor* actor);
    void QueueClothRelease(PhysicsCloth* cloth);  // 0x00829D90
    void QueueControllerRelease(void* controller);  // 0x00829E10
    void PushFilter(bool value, const NxGroupsMask& a, const NxGroupsMask& b);  // 0x0082D900, ret 0xC
    void PushFilterOps(int a, int b, int c);  // 0x0082A150
    void PopFilter();  // 0x0082C930
    void PopFilterOps();  // 0x008248A0

    Multithreading::Mutex mutex;  // +0x4
    union { void* sceneObject; NxScene* nxScene; };  // +0x24
    NxControllerManager* controllerManager;  // +0x28
    PhysicsWorld* world;  // +0x2C
    char pad_0030[0xAC - 0x30];  // +0x30: the material maps and vectors (see above)
    bool simulationEnabled;  // +0xAC, slots 21-23
    bool paused;  // +0xAD, slots 24-25
    char pad_00AE[0xD0 - 0xAE];  // +0xAE: the contact and trigger reports, a float
    bool resultsPending;  // +0xD0: tested by FetchResults 0x00822E20 before fetching, cleared after under the lock
    char pad_00D1[0x188 - 0xD1];  // +0xD1: the dynamic-actor set (+0xD4), the actor/mesh/release lists, the filter stacks
    bool muteActorPoseErrors;  // +0x188, slot 29
    bool unk189;  // +0x189, slots 27-28
    bool promoteStaticToKinematic;  // +0x18A, slots 30-31
    bool staticPhysicsLoaded;  // +0x18B, slot 37
    char pad_018C[0x19C - 0x18C];  // +0x18C: the filter stack tops
};
}
