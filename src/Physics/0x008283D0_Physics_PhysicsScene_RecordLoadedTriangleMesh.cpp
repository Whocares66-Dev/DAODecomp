// Candidate for 0x008283D0 Physics::PhysicsScene::RecordLoadedTriangleMesh.

namespace std {
template<class T>
struct vector {
    void push_back(const T& v);
    int VectorIndexOf(T* value);
};
}

namespace Physics {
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
    void RecordLoadedTriangleMesh(void* triangleMesh);
    char pad0[0xF0];                    // +0x04 .. +0xF3
    std::vector<unsigned int> meshIds;  // +0xF4
};
}

// FUNCTION: 0x008283D0
namespace Physics {
void PhysicsScene::RecordLoadedTriangleMesh(void* triangleMesh)
{
    if (triangleMesh != 0) {
        if (meshIds.VectorIndexOf((unsigned int*)&triangleMesh) == -1) {
            meshIds.push_back((unsigned int&)triangleMesh);
        }
    }
}
}
