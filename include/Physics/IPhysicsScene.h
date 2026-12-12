#pragma once

#include <vector>

namespace ECBase
{
class ECString;
template <class T> class ECDynArray;
} // namespace ECBase

// Physics::IPhysicsScene: the abstract scene interface. Its own vftable
// 0x00B26E4C has 38 slots (the destructor and 37 pure slots, `_purecall`);
// PhysicsScene (vftable 0x00B272D4) overrides them all and adds Step as
// slot 38. Signatures are the library's where it has a `signature` row, else
// the matched definition of the PhysicsScene override
// (src/Physics/0x0082xxxx_Physics_PhysicsScene_*.cpp), checked against each
// override's `ret` size. Slots 13-16 load their endpoint vectors with
// aligned 16-byte reads, including the capsule endpoints supplied by CCCreature.

namespace Gff4
{
class StructReader;
}
namespace Math
{
class CollisionOutputParameter;
class Vector4f;
} // namespace Math
namespace Pathfinding
{
class Grid;
}
namespace Physics
{
class Contact;
class PhysicsActor;
class IPhysicsActor;
class RigidBodyPrototype;
class MaterialPrototype;
class IPhysicsTriggerReport;
class PhysicsObject;
class ISimulatable;
class PhysicsTrigger;
class IPhysicsController;
struct SCtrlDesc;
typedef Math::CollisionOutputParameter RaycastResult;
class IPhysicsScene
{
  public:
    // slot 0: empty and inline (PhysicsScene's destructor stores this vftable
    // itself at its end); 0x00821410 is its out-of-line copy and 0x00821420 the
    // deleting destructor, both emitted with PhysicsScene's unit
    virtual ~IPhysicsScene()
    {
    }
    virtual PhysicsObject *CreatePhysicsObject(
        const float *position,
        ISimulatable *owner) = 0;                                    // slot 1, ret 8 (SpeedTreeInstance::AttachToPhysicsScene
                                                             // passes its position)
    virtual PhysicsTrigger *CreateTrigger(RigidBodyPrototype *prototype, int b) = 0; // slot 2, ret 8
    virtual IPhysicsController *CreateController(SCtrlDesc *desc) = 0; // slot 3, ret 4
    virtual bool RaycastClosestSegment(RaycastResult *out, const float *origin, const float *end, unsigned filter,
                                       bool flag) = 0; // slot 4, ret 0x14
    virtual bool RaycastClosestSegmentMasked(Math::CollisionOutputParameter *out, const Math::Vector4f *start,
                                             const Math::Vector4f *end, unsigned mask, unsigned filter,
                                             bool masked) = 0; // slot 5, ret 0x18
    virtual void RaycastAllSegment(std::vector<Math::CollisionOutputParameter> *hits, const float *origin, const float *end, unsigned mask, int p5,
                                   bool p6) = 0; // slot 6, ret 0x18
    virtual bool RaycastClosestRay(RaycastResult *out, const float *origin, const float *dir, unsigned hitMask,
                                   unsigned flag) = 0; // slot 7, ret 0x14
    virtual void RaycastAllRay(std::vector<Math::CollisionOutputParameter> *hits, const float *origin, const float *dir, unsigned mask,
                               int p5) = 0; // slot 8, ret 0x14
    virtual bool RaycastAnySegment(const Math::Vector4f *origin, const Math::Vector4f *end, unsigned int hitMask,
                                   bool flag) = 0; // slot 9, ret 0x10
    virtual bool RaycastAnyRay(const float *origin, const float *dir, unsigned int hitMask,
                               bool flag) = 0; // slot 10, ret 0x10
    virtual bool RaycastActor(RaycastResult *out, PhysicsActor *object, const float *origin, const float *dir,
                              unsigned mask) = 0; // slot 11, ret 0x14
    virtual bool OverlapSphere(ECBase::ECDynArray<Math::CollisionOutputParameter> *hits, const float *center, float radius, unsigned mask,
                               std::vector<unsigned int> *filter) = 0; // slot 12, ret 0x14
    virtual bool OverlapCapsule(const Math::Vector4f *p0, const Math::Vector4f *p1, float radius, unsigned mask,
                                ECBase::ECDynArray<Math::CollisionOutputParameter> *hits,
                                std::vector<unsigned int> *filter) = 0; // slot 13, ret 0x18
    virtual bool OverlapBox(ECBase::ECDynArray<Math::CollisionOutputParameter> *hits, const Math::Vector4f *p0,
                            const Math::Vector4f *p1, float height, float width, unsigned mask,
                            std::vector<unsigned int> *filter) = 0; // slot 14, ret 0x1C
    virtual bool SweepCapsule(ECBase::ECDynArray<Math::CollisionOutputParameter> *hits, const Math::Vector4f *start,
                              const Math::Vector4f *end, float radius, unsigned mask,
                              std::vector<unsigned int> *filter) = 0; // slot 15, ret 0x18
    virtual bool SweepBox(ECBase::ECDynArray<Math::CollisionOutputParameter> *hits, const Math::Vector4f *start,
                          const Math::Vector4f *end, float height, float width, unsigned mask,
                          std::vector<unsigned int> *filter) = 0;      // slot 16, ret 0x1C
    virtual unsigned CreateMaterial(MaterialPrototype *prototype) = 0; // slot 17, ret 4
    virtual void ReleaseMaterial(ECBase::ECString *name) = 0;                      // slot 18, ret 4
    virtual void ReleaseMaterialAndPrototype(ECBase::ECString *name) = 0;          // slot 19, ret 4
    virtual void ReleaseAllMaterials() = 0;                            // slot 20
    virtual void EnableSimulation() = 0;                               // slot 21: +0xAC = 1
    virtual void DisableSimulation() = 0;                              // slot 22: +0xAC = 0
    virtual bool IsSimulationEnabled() = 0;                            // slot 23: +0xAC
    virtual void Pause() = 0;                                          // slot 24: +0xAD = 1
    virtual void Resume() = 0;                                         // slot 25: +0xAD = 0
    virtual void SetTriggerReport(IPhysicsTriggerReport *report) = 0;                      // slot 26, ret 4
    virtual bool vfunction28() = 0;                                    // slot 27: +0x189 == 0
    virtual void vfunction29(bool value) = 0;                          // slot 28: +0x189
    virtual void SetMuteActorPoseErrors(bool value) = 0;               // slot 29: +0x188
    virtual bool GetPromoteStaticToKinematic() = 0;                    // slot 30: +0x18A
    virtual void SetPromoteStaticToKinematic(bool value) = 0;          // slot 31: +0x18A
    virtual void GetContacts(IPhysicsActor *filter, ECBase::ECDynArray<Contact> *out) = 0;             // slot 32, ret 8
    virtual void GetFilteredContacts(ECBase::ECDynArray<Contact> *out) = 0;                   // slot 33, ret 4
    virtual void LoadEnvStatPhys(Gff4::StructReader *in) = 0;          // slot 34, ret 4
    virtual bool SaveStaticPhysics(Pathfinding::Grid *grid, void **out, int *size,
                                   bool remove) = 0;           // slot 35, ret 0x10
    virtual bool LoadStaticPhysics(void *data, bool flag) = 0; // slot 36, ret 8
    virtual bool IsStaticPhysicsLoaded() = 0;                  // slot 37: +0x18B
    IPhysicsScene *DeletingDestructor(unsigned char flags);
};
} // namespace Physics
