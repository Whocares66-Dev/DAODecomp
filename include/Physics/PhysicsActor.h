#pragma once
// Physics::PhysicsActor: one engine actor over a set of PhysX actors (vftable
// 0x00B26D2C, 34 slots; RTTI 0x00C127A0: PhysicsActor : IPhysicsActor :
// Graphics::IMemoryFootprint, single inheritance). 0xCC bytes. Slot names are
// the library's (each slot's address names its member); slots 13, 17, 19, 20
// and 26 are folded stubs (getters/setters of +0x40, false, +0x1C, +0x48),
// named from their use. Evidence: dev/2026-11-24-cluster-PO.md. Fields from the
// constructor 0x0081EFC0 and the small accessors; the rest (from +0x24) not
// declared yet.
#include "Graphics/IMemoryFootprint.h"
#include "Physics/IPhysicsActor.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"

class NxActor;
class NxShape;
class NxShapeDesc;
class NxConvexMesh;
class NxTriangleMesh;
class Quaternion;
struct Vector3f;
namespace Physics
{
class RigidBodyPrototype;
class ShapePrototype;
struct JointPrototype;
class LinkedObjectPrototype;
class Joint;
struct ShapeRef;
class PhysicsObject;
class PhysicsScene;
class ISimulatable;
class ISimulatableNode;

class PhysicsActor : public IPhysicsActor
{
  public:
    virtual ~PhysicsActor();                                // 0  0x0081F100 (deleting 0x008202E0)
    virtual void GetMemoryFootprint(int *size, int *extra); // 1  0x0081E3F0
    virtual void *GetGlobalPose(void *out);                 // 2  0x0081DD10
    virtual void SetGlobalPose(const float *pose);          // 3  0x0081E860
    virtual void AddForceAtPos(const float *force, const float *pos,
                               int mode); // 4  0x0081DD70
    virtual void AddForceAtLocalPos(const float *force, const float *pos,
                                    int mode); // 5  0x0081DE30
    virtual void AddLocalForceAtPos(const float *force, const float *pos,
                                    int mode); // 6  0x0081DEF0
    virtual void AddLocalForceAtLocalPos(const float *force, const float *pos,
                                         int mode);             // 7  0x0081DFB0
    virtual void AddForce(const float *force, int mode);        // 8  0x0081E070
    virtual void AddLocalForce(const float *force, int mode);   // 9  0x0081E120
    virtual void AddTorque(const float *torque, int mode);      // 10 0x0081E1D0
    virtual void AddLocalTorque(const float *torque, int mode); // 11 0x0081E280
    virtual void SetKinematic(bool on);                         // 12 0x0081E330
    virtual int GetUnk40() { return unk40; }                                     // 13 folded getter of +0x40 (0x00875210)
    virtual bool IsDynamic();                                   // 14 0x0081CE50
    virtual bool IsKinematic();                                 // 15 0x0081F0D0
    virtual bool IsStatic();                                    // 16 0x0081F0E0
    virtual bool ReturnsFalse();                                // 17 folded `return false` (0x005C5E80)
    virtual ISimulatable *GetOwnerSimulatable();                // 18 0x0081CDB0
    virtual void SetUnk1C(void *value);                         // 19 folded setter of +0x1C (0x0081CDD0)
    virtual void *GetUnk1C();                                   // 20 folded getter of +0x1C (0x0086A210)
    virtual void GetJointsWithActor(PhysicsActor *actor,
                                    void *out);                 // 21 0x00820010
    virtual void SetGroupsMaskBits(unsigned int mask, bool on); // 22 0x0081E420
    virtual bool HasGroupsMaskBits(unsigned int mask);          // 23 0x0081E520
    virtual void SetGroupsMask(unsigned int mask);              // 24 0x0081E5F0
    virtual unsigned int GetGroupsMask();                       // 25 0x0081E6C0
    virtual int GetUnk48();                                     // 26 folded getter of +0x48 (0x0081F0F0)
    virtual float *GetRandomPointInside(float *out);            // 27 0x0081E970
    virtual NxActor *GetNxActor(unsigned int index);            // 28 0x0081E920
    virtual void ReleaseOwner();                                // 29 0x0081CD70
    virtual void RemoveFromScene();                             // 30 0x0081CD90
    virtual void SetRoomId(int roomId);                         // 31 0x0081EA30
    virtual int Slot32();                                       // 32 0x00424040, unnamed
    virtual ECBase::ECString *GetName();                        // 33 0x00A11390, unnamed

    PhysicsActor(int a, int b); // 0x0081EFC0
    bool Create(RigidBodyPrototype *prototype, void *owner, int group,
                bool forceStatic);             // 0x00820470
    void CreateJoints();                       // 0x0081FDF0
    void CreateTriggerShapes(float margin);    // 0x00820120
    ShapeRef FindShapeByName(void *name);      // 0x0081EBB0
    void CreateLinkedObjects();                // 0x0081FF00
    void SetGlobalPosition(float *pos);        // 0x0081E780
    void SetGlobalOrientation(Quaternion *q);  // 0x0081E7F0
    void ReleaseNxActorAt(unsigned int index); // 0x0081EAA0
    void ReleaseNxActor(NxActor *actor);       // 0x0081ED60
    bool MakeBoxShapeDesc(ECBase::ECDynArray<NxShapeDesc *> *out,
                          ShapePrototype *prototype); // 0x0081F320
    bool MakeCapsuleShapeDesc(ECBase::ECDynArray<NxShapeDesc *> *out,
                              ShapePrototype *prototype); // 0x0081F540
    bool MakeSphereShapeDesc(ECBase::ECDynArray<NxShapeDesc *> *out,
                             ShapePrototype *prototype); // 0x0081F730
    void MakeTriangleMeshShapeDesc(ECBase::ECDynArray<NxShapeDesc *> *out,
                                   ShapePrototype *prototype); // 0x0081F910
    void MakeConvexShapeDesc(ECBase::ECDynArray<NxShapeDesc *> *out,
                             ShapePrototype *prototype); // 0x0081FB50
    void AddShapesOf(NxActor *actor);                    // 0x0081FD90
    // 0x00820300: the Make*ShapeDesc for the prototype's kind, then its material
    // index, collision mask and group set on the last description
    bool CreateShapeDesc(ECBase::ECDynArray<NxShapeDesc *> *out,
                         ShapePrototype *prototype);       // 0x00820300
    PhysicsActor *DeletingDestructor(unsigned char flags); // 0x008202E0, the scalar deleting destructor

    // the constructor's first argument; RemoveFromScene 0x0081CD90 hands it this
    // (its slot 6, RemoveActor), then clears it
    PhysicsObject *object; // +0x04
    // the constructor's second argument; the destructor 0x0081F100 releases
    // through its NxScene
    PhysicsScene *scene;                    // +0x08
    ECBase::ECDynArray<NxActor *> nxActors; // +0x0C (count constructor 0x0040D610)
    // slots 19/20; ReleaseOwner 0x0081CD70 calls its ClearPhysicsActor and clears
    // it, GetOwnerSimulatable 0x0081CDB0 returns its GetOwnerSimulatable
    ISimulatableNode *node; // +0x1C
    bool unk20;             // +0x20: GetOwnerSimulatable answers 0 while set
    // the constructor builds it with the string constructor 0x004C0D90;
    // GetMemoryFootprint 0x0081E3F0 adds twice its length (+0x38) to 0xCC
    ECBase::ECString name; // +0x24
    int unk40;             // +0x40: -1 after the constructor; slot 13; IsDynamic: == 0
    int unk44;             // +0x44: -1 after the constructor
    int unk48;             // +0x48: slot 26; the constructor leaves it
    // The arrays: the constructor builds each with ECDynArray's count constructor
    // (0). +0x4C: AddShapesOf 0x0081FD90 appends an NxActor's getShapes();
    // CreateTriggerShapes 0x00820120 builds a trigger shape from each and appends
    // it to +0x5C, after releasing the old ones through NxActor::releaseShape
    ECBase::ECDynArray<NxShape *> shapes;        // +0x4C
    ECBase::ECDynArray<NxShape *> triggerShapes; // +0x5C
    // the destructor 0x0081F100 hands each to NxPhysicsSDK::releaseConvexMesh /
    // releaseTriangleMesh; MakeTriangleMeshShapeDesc 0x0081F910 appends the mesh
    // it creates
    ECBase::ECDynArray<NxConvexMesh *> convexMeshes;     // +0x6C
    ECBase::ECDynArray<NxTriangleMesh *> triangleMeshes; // +0x7C
    // CreateJoints 0x0081FDF0 calls each prototype's CreateJoint (slot 2) with
    // the actor its name (+0x7C) finds, appends a non-null result to +0xAC and
    // empties this; GetJointsWithActor 0x00820010 asks each joint for its actors
    ECBase::ECDynArray<JointPrototype *> jointPrototypes; // +0x8C
    // CreateLinkedObjects 0x0081FF00: the same walk over the linked-object
    // prototypes, results appended to +0xBC
    ECBase::ECDynArray<LinkedObjectPrototype *> linkedObjectPrototypes; // +0x9C
    ECBase::ECDynArray<Joint *> joints;                                 // +0xAC
    ECBase::ECDynArray<void *> linkedObjects;                           // +0xBC
};

// The shape samplers: a random point in a shape's volume (the result written through out, which is returned),
// and a random point on its surface with the normal there. Their bodies never read ecx and take their arguments
// as __stdcall does, but every caller loads the actor into ecx first (the emitter spawn loops
// ObjectNodeEmitterSprite<PhysicsSpriteParticle>::Update 0x00553A77 / 0x00553A8F, ObjectNodeEmitterMesh::Update
// 0x0058459A / 0x005845B0, GetRandomPointInside 0x0081EA12): the calls go through these member-shaped types.
float *__stdcall GetRandomPointInShape(float *out, NxShape *shape);                                     // 0x0081CE60
void __stdcall GetRandomPointAndNormalInShape(NxShape *shape, Vector3f *outPoint, Vector3f *outNormal); // 0x0081D190
typedef float *(__thiscall *ShapePointSampler)(PhysicsActor *, float *out, NxShape *);
typedef void(__thiscall *ShapePointAndNormalSampler)(PhysicsActor *, NxShape *, Vector3f *, Vector3f *);
} // namespace Physics
