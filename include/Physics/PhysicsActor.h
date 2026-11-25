#pragma once
// Physics::PhysicsActor: one engine actor over a set of PhysX actors (vftable 0x00B26D2C, 34 slots; RTTI 0x00C127A0:
// PhysicsActor : IPhysicsActor : Graphics::IMemoryFootprint, single inheritance). 0xCC bytes. Slot names are the
// library's (each slot's address names its member); slots 13, 17, 19, 20 and 26 are folded stubs (getters/setters of
// +0x40, false, +0x1C, +0x48), named from their use. Evidence: dev/2026-11-24-cluster-PO.md.
// Fields from the constructor 0x0081EFC0 and the small accessors; the rest (from +0x24) not declared yet.
#include "Graphics/IMemoryFootprint.h"
#include "ECBase/ECDynArray.h"

class NxActor;
class Quaternion;
namespace ECBase { class ECString; }
namespace Physics {
class RigidBodyPrototype;
struct ShapeRef;
class PhysicsObject;
class PhysicsScene;
class ISimulatableNode;

// no vftable of its own in the exe; the interface's slots are declared on PhysicsActor
class IPhysicsActor : public Graphics::IMemoryFootprint {
};

class PhysicsActor : public IPhysicsActor {
public:
    virtual ~PhysicsActor();                                                   // 0  0x0081F100 (deleting 0x008202E0)
    virtual void GetMemoryFootprint(int* size, int* extra);                    // 1  0x0081E3F0
    virtual void* GetGlobalPose(void* out);                                    // 2  0x0081DD10
    virtual void SetGlobalPose(const float* pose);                             // 3  0x0081E860
    virtual void AddForceAtPos(const float* force, const float* pos, int mode);            // 4  0x0081DD70
    virtual void AddForceAtLocalPos(const float* force, const float* pos, int mode);       // 5  0x0081DE30
    virtual void AddLocalForceAtPos(const float* force, const float* pos, int mode);       // 6  0x0081DEF0
    virtual void AddLocalForceAtLocalPos(const float* force, const float* pos, int mode);  // 7  0x0081DFB0
    virtual void AddForce(const float* force, int mode);                       // 8  0x0081E070
    virtual void AddLocalForce(const float* force, int mode);                  // 9  0x0081E120
    virtual void AddTorque(const float* torque, int mode);                     // 10 0x0081E1D0
    virtual void AddLocalTorque(const float* torque, int mode);                // 11 0x0081E280
    virtual void SetKinematic(bool on);                                        // 12 0x0081E330
    virtual int GetUnk40();                                                    // 13 folded getter of +0x40 (0x00875210)
    virtual bool IsDynamic();                                                  // 14 0x0081CE50
    virtual bool IsKinematic();                                                // 15 0x0081F0D0
    virtual bool IsStatic();                                                   // 16 0x0081F0E0
    virtual bool ReturnsFalse();                                               // 17 folded `return false` (0x005C5E80)
    virtual int GetOwnerSimulatable();                                         // 18 0x0081CDB0
    virtual void SetUnk1C(void* value);                                        // 19 folded setter of +0x1C (0x0081CDD0)
    virtual void* GetUnk1C();                                                  // 20 folded getter of +0x1C (0x0086A210)
    virtual void GetJointsWithActor(PhysicsActor* actor, void* out);           // 21 0x00820010
    virtual void SetGroupsMaskBits(unsigned int mask, bool on);                // 22 0x0081E420
    virtual bool HasGroupsMaskBits(unsigned int mask);                         // 23 0x0081E520
    virtual void SetGroupsMask(unsigned int mask);                             // 24 0x0081E5F0
    virtual unsigned int GetGroupsMask();                                      // 25 0x0081E6C0
    virtual int GetUnk48();                                                    // 26 folded getter of +0x48 (0x0081F0F0)
    virtual float* GetRandomPointInside(float* out);                           // 27 0x0081E970
    virtual NxActor* GetNxActor(unsigned int index);                           // 28 0x0081E920
    virtual void ReleaseOwner();                                               // 29 0x0081CD70
    virtual void RemoveFromScene();                                            // 30 0x0081CD90
    virtual void SetRoomId(int roomId);                                        // 31 0x0081EA30
    virtual int Slot32();                                                      // 32 0x00424040, unnamed
    virtual ECBase::ECString* GetName();                                       // 33 0x00A11390, unnamed

    PhysicsActor(int a, int b);                                                // 0x0081EFC0
    void Create(RigidBodyPrototype* prototype, void* owner, int a, int b);     // 0x00820470
    void CreateJoints();                                                       // 0x0081FDF0
    void CreateTriggerShapes(float margin);                                    // 0x00820120
    ShapeRef FindShapeByName(void* name);                                      // 0x0081EBB0
    void CreateLinkedObjects();                                                // 0x0081FF00
    void SetGlobalPosition(float* pos);                                        // 0x0081E780
    void SetGlobalOrientation(Quaternion* q);                                  // 0x0081E7F0

    // the constructor's first argument; RemoveFromScene 0x0081CD90 hands it this (its slot 6, RemoveActor), then clears it
    PhysicsObject* object;                                                     // +0x04
    // the constructor's second argument; the destructor 0x0081F100 releases through its NxScene
    PhysicsScene* scene;                                                       // +0x08
    ECBase::ECDynArray<NxActor*> nxActors;                                     // +0x0C (count constructor 0x0040D610)
    // slots 19/20; ReleaseOwner 0x0081CD70 calls its ClearPhysicsActor and clears it, GetOwnerSimulatable 0x0081CDB0
    // returns its GetOwnerSimulatable
    ISimulatableNode* node;                                                    // +0x1C
    bool unk20;                                                                // +0x20: GetOwnerSimulatable answers 0 while set
    char pad24[0x40 - 0x24];                                                   // +0x24: a string (0x004C0D90), not yet declared
    int unk40;                                                                 // +0x40: -1 after the constructor; slot 13; IsDynamic: == 0
    char pad44[0xCC - 0x44];                                                   // +0x44..+0xCC, not yet declared
};
}
