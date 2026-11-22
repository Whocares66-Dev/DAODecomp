#pragma once

namespace Physics {
class MaterialPrototype;
class IPhysicsScene {
public:
    virtual __forceinline ~IPhysicsScene();
    virtual void CreatePhysicsObject() = 0;
    virtual void CreateTrigger() = 0;
    virtual void CreateController() = 0;
    virtual void RaycastClosestSegment() = 0;
    virtual void RaycastClosestSegmentMasked() = 0;
    virtual void RaycastAllSegment() = 0;
    virtual void RaycastClosestRay() = 0;
    virtual void RaycastAllRay() = 0;
    virtual void RaycastAnySegment() = 0;
    virtual void RaycastAnyRay() = 0;
    virtual void RaycastActor() = 0;
    virtual void OverlapSphere() = 0;
    virtual void OverlapCapsule() = 0;
    virtual void OverlapBox() = 0;
    virtual void SweepCapsule() = 0;
    virtual void SweepBox() = 0;
    // Older standalone scene definitions still override the argumentless
    // placeholder. Both declarations describe vtable slot 17.
#ifdef DAO_PHYSICS_TYPED_CREATE_MATERIAL
    virtual unsigned CreateMaterial(MaterialPrototype*) = 0;
#else
    virtual void CreateMaterial() = 0;
#endif
    virtual void ReleaseMaterial() = 0;
    virtual void ReleaseMaterialAndPrototype() = 0;
    virtual void ReleaseAllMaterials() = 0;
    virtual void EnableSimulation() = 0;
    virtual void DisableSimulation() = 0;
    virtual bool IsSimulationEnabled() = 0;
    virtual void Pause() = 0;
    virtual void Resume() = 0;
    virtual void SetTriggerReport() = 0;
    virtual bool vfunction28() = 0;
    virtual void vfunction29(bool value) = 0;
    virtual void SetMuteActorPoseErrors(bool value) = 0;
    virtual void GetPromoteStaticToKinematic() = 0;
    virtual void SetPromoteStaticToKinematic(bool value) = 0;
    virtual void GetContacts() = 0;
    virtual void GetFilteredContacts(void* out) = 0;
    virtual void LoadEnvStatPhys() = 0;
    virtual void SaveStaticPhysics() = 0;
    virtual void LoadStaticPhysics() = 0;
    virtual bool IsStaticPhysicsLoaded() = 0;
    IPhysicsScene* DeletingDestructor(unsigned char flags);
};
}


