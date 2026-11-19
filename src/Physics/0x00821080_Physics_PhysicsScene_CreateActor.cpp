void* operator_new(unsigned int size);

namespace Physics {
class RigidBodyPrototype;
class PhysicsActor;

struct SceneContext {
    int unk0;
    int unk4;
};

class PhysicsActor {
public:
    char pad0[0xcc];
    PhysicsActor(int a, int b);
    void Create(RigidBodyPrototype* desc, int a, int b, int c);
};

class PhysicsTrigger {
public:
    PhysicsTrigger(int p);
    int unk0;
    int unk4;
};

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
    virtual void CreateMaterial();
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
    char pad0[0x20];
    SceneContext* unk24;
    PhysicsActor* CreateActor(RigidBodyPrototype* desc);
};
}

// FUNCTION: 0x00821080
namespace Physics {
PhysicsActor* PhysicsScene::CreateActor(RigidBodyPrototype* desc)
{
    PhysicsActor* actor = new PhysicsActor(0, unk24->unk4);
    actor->Create(desc, 0, 0, 1);
    return actor;
}
}
