void* operator_new(unsigned int size);

namespace Physics {
class PhysicsObject {
public:
    PhysicsObject(class PhysicsScene* scene, void* owner);
    int unk0;
    char pad4[0x2C];
};

class PhysicsScene {
public:
    virtual void Step();
    virtual ~PhysicsScene();
    virtual PhysicsObject* CreatePhysicsObject(int a, void* owner);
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
    char pad0[0xA9];
    bool unkAD;
};
}

// FUNCTION: 0x0082C400
namespace Physics {
PhysicsObject* PhysicsScene::CreatePhysicsObject(int a, void* owner)
{
    return new PhysicsObject(this, owner);
}
}
