#pragma once
// Physics::PhysicsParticleActor: the one-shape actor of a physics sprite particle (vftable 0x00B26C2C, 33 slots; RTTI
// 0x00C1268C: PhysicsParticleActor : IPhysicsActor : Graphics::IMemoryFootprint). 0x18 bytes: PhysicsSpriteParticle::
// CreatePhysicsActor 0x00554080 allocates it with operator new(0x18).
// Fields from the constructor 0x00819950 (+4 = its argument, +8 = 0, +0xC = -1, +0x14 = 0), Create 0x0081AD50 (+0x14 =
// owner, +0xC = the prototype's +0x50), GetNxActor 0x008197B0 (+8) and ClearEmitter 0x008197D0 (+0x14 = 0).
// Slots 0-12 are declared, with the library's names and IPhysicsActor's signatures (Physics/PhysicsActor.h, the same
// interface); the folded stubs from slot 13 on are not declared yet.
#include "Physics/PhysicsActor.h"  // Physics::IPhysicsActor

class NxActor;
class NxShape;
class NxShapeDesc;
struct Vector3f;
namespace Physics {
class PhysicsScene;
class RigidBodyPrototype;
class ShapePrototype;

class PhysicsParticleActor : public IPhysicsActor {
public:
    virtual ~PhysicsParticleActor();                                                       // 0  0x008199B0 (deleting 0x0081A7C0)
    virtual void GetMemoryFootprint(int* size, int* extra);                                // 1  0x00819800
    virtual void* GetGlobalPose(void* out);                                                // 2  0x00819B60
    virtual void SetGlobalPose(const float* pose);                                         // 3  0x00819B90
    virtual void AddForceAtPos(const float* force, const float* pos, int mode);            // 4  0x00819BF0
    virtual void AddForceAtLocalPos(const float* force, const float* pos, int mode);       // 5  0x00819C80
    virtual void AddLocalForceAtPos(const float* force, const float* pos, int mode);       // 6  0x00819D10
    virtual void AddLocalForceAtLocalPos(const float* force, const float* pos, int mode);  // 7  0x00819DA0
    virtual void AddForce(const float* force, int mode);                                   // 8  0x00819E30
    virtual void AddLocalForce(const float* force, int mode);                              // 9  0x00819EB0
    virtual void AddTorque(const float* torque, int mode);                                 // 10 0x00819F30
    virtual void AddLocalTorque(const float* torque, int mode);                            // 11 0x00819FB0
    virtual void SetKinematic(bool on);                                                    // 12 0x00819770
    virtual int GetMode();                                                                 // 13 0x0053CC40 (folded getter of +0x0C)
    virtual bool IsDynamic();                                                              // 14 0x00819980
    virtual bool IsKinematic();                                                            // 15 0x00819990
    virtual bool IsStatic();                                                               // 16 0x008199A0
    virtual bool ReturnsTrue();                                                            // 17 0x004137C0 (Stub::ReturnTrue)
    virtual int Slot18();                                                                  // 18 0x004137B0 (Stub::ReturnZero)
    virtual void Slot19(void* arg);                                                        // 19 0x00455850 (Stub::NoOp_4)
    virtual int Slot20();                                                                  // 20 0x004137B0 (Stub::ReturnZero)
    virtual void GetJointsWithActor(void* otherActor, std::vector<unsigned int>& outVector); // 21 0x0081AC40
    virtual void SetGroupsMaskBits(unsigned int mask, bool on);                            // 22 0x00819A40
    virtual bool HasGroupsMaskBits(unsigned int mask);                                     // 23 0x00819AC0
    virtual void SetGroupsMask(unsigned int mask);                                         // 24 0x00819AF0
    virtual unsigned int GetGroupsMask();                                                  // 25 0x00819B30
    virtual int GetUnk10();                                                                // 26 0x0041F050 (Stub::GetDword_0x10)
    virtual float* GetRandomPoint(float* out);                                             // 27 0x0081A850
    virtual NxActor* GetNxActor(unsigned int index);                                       // 28 0x008197B0
    virtual void Slot29();                                                                 // 29 0x005BDCF0 (Stub::NoOp)
    virtual void Slot30();                                                                 // 30 0x005BDCF0 (Stub::NoOp)
    virtual void SetRoomId(int roomId);                                                    // 31 0x008197E0
    virtual void Slot32(void* arg);                                                        // 32 0x00455850 (Stub::NoOp_4)

    explicit PhysicsParticleActor(PhysicsScene* scene);                                    // 0x00819950
    bool Create(const float* position, const float* velocity, float gravity, RigidBodyPrototype* prototype, void* owner,
                int group);                                                                // 0x0081AD50
    void ClearEmitter();                                                                   // 0x008197D0
    void SetSphereRadius(float radius);                                                    // 0x0081A270
    Vector3f* GetRandomPointInShape(Vector3f* out, NxShape* shape);                        // 0x0081A030
    bool MakeBoxShapeDesc(NxShapeDesc** out, ShapePrototype* proto);      // 0x0081A880
    bool MakeSphereShapeDesc(NxShapeDesc** out, ShapePrototype* proto);   // 0x0081AA80
    bool CreateShapeDesc(void** outDesc, ShapePrototype* prototype);                       // 0x0081AC50
    // folded accessors of the owner (+0x14): Stub::GetDword_0x14 / Stub::SetDword_0x14
    void* GetOwner();
    void SetOwner(void* owner);

    PhysicsScene* scene;  // +0x04
    NxActor* nxActor;     // +0x08
    int mode;             // +0x0C, -1 at construction
    int unk10;            // +0x10
    void* owner;          // +0x14, the particle
};
}
typedef char PhysicsParticleActor_size_0x18[sizeof(Physics::PhysicsParticleActor) == 0x18 ? 1 : -1];
