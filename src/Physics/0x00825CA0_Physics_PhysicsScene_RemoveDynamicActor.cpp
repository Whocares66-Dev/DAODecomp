namespace Physics
{
class PhysicsActor;
}

namespace std
{
struct set
{
    void *find(void *out, void *key);
    void FUN_00824B30(void *out, void *key);
};
} // namespace std

namespace Physics
{
class PhysicsScene
{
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
    virtual void GetFilteredContacts(void *out);
    virtual void LoadEnvStatPhys();
    virtual void SaveStaticPhysics();
    virtual void LoadStaticPhysics();
    virtual bool IsStaticPhysicsLoaded();
    void RemoveDynamicActor(void *actor);
    int pad0[0x34];         // +0x04 .. +0xd3
    std::set dynamicActors; // +0xd4
};

// FUNCTION: 0x00825CA0
void PhysicsScene::RemoveDynamicActor(void *actor)
{
    int it[3];
    int res[3];
    dynamicActors.find(&it, &actor);
    dynamicActors.FUN_00824B30(&res, &it);
}
} // namespace Physics
