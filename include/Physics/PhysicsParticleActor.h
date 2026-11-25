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
namespace Physics {
class PhysicsScene;
class RigidBodyPrototype;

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

    explicit PhysicsParticleActor(PhysicsScene* scene);                                    // 0x00819950
    bool Create(const float* position, const float* velocity, float gravity, RigidBodyPrototype* prototype, void* owner,
                int group);                                                                // 0x0081AD50
    void ClearEmitter();                                                                   // 0x008197D0
    void SetSphereRadius(float radius);                                                    // 0x0081A270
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
