#include "Physics/Joint.h"
#include "Graphics/IMemoryFootprint.h"
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "Physics/PhysicsWorld.h"

struct Vec3 { float x,y,z,w; };
struct Quat { float x,y,z,w; };
namespace Physics {
class PhysicsActor {
public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual NxActor* GetNxActor(unsigned int);
 int unk4; void* unk8;
};
class D6Joint : public Joint { public: D6Joint(void* p):Joint(p) {} virtual ~D6Joint(); };
NxVec3 ToNxVec3(const Vec3&);
NxQuat ToNxQuat(const Quat&);
NxJointLimitSoftDesc ToNxJointLimitSoftDesc(const void*);
NxJointDriveDesc ToNxJointDriveDesc(const void*);
int ToNxD6JointMotion(int*);
int ToNxJointProjectionMode(int*);
class D6JointPrototype {
public:
 char pad0[0x10]; Vec3 unk10,unk20,unk30,unk40,unk50,unk60; float unk70,unk74; char unk78; char pad79[0x27];
 int unkA0,unkA4,unkA8,unkAC,unkB0,unkB4;
 int unkB8[4],unkC8[4],unkD8[4],unkE8[4],unkF8[4];
 int unk108[4],unk118[4],unk128[4],unk138[4],unk148[4],unk158[4];
 int pad168[2]; Vec3 unk170; Quat unk180; Vec3 unk190,unk1A0; int unk1B0; float unk1B4,unk1B8,unk1BC; int field_0x1C0;
 unsigned int GetFlags(); Joint* CreateJoint(PhysicsActor*, PhysicsActor*);
};
}

namespace Graphics {

}

namespace Physics {
class JointPrototype : public Graphics::IMemoryFootprint {
public:
    int pad0[0x27];
    JointPrototype(const ECBase::ECString& name);
    virtual ~JointPrototype();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void CreateJoint() = 0;
    virtual JointPrototype* Clone() = 0;
    void CopyCommonFieldsTo(void* dest);
};

class FixedJointPrototype : public JointPrototype {
public:
    FixedJointPrototype(const ECBase::ECString& name) : JointPrototype(name) {}
    FixedJointPrototype();
    virtual ~FixedJointPrototype() {}
    virtual void CreateJoint();
    virtual JointPrototype* Clone();
};
}

namespace Physics {

// From src/Physics/0x008362B0_Physics_D6JointPrototype_CreateJoint.cpp
// FUNCTION: 0x008362B0
Physics::Joint* Physics::D6JointPrototype::CreateJoint(PhysicsActor* a, PhysicsActor* b)
{
 NxD6JointDesc desc;
 NxActor* actor0 = a->GetNxActor(0);
 NxActor* actor1 = b->GetNxActor(0);
 void* owner = a->unk8;
 NxScene* scene = *(NxScene**)((char*)owner + 0x24);
 desc.actor[0] = actor0; desc.actor[1] = actor1;
 desc.localNormal[0] = ToNxVec3(unk10); desc.localNormal[1] = ToNxVec3(unk20);
 desc.localAxis[0] = ToNxVec3(unk30); desc.localAxis[1] = ToNxVec3(unk40);
 desc.localAnchor[0] = ToNxVec3(unk50); desc.localAnchor[1] = ToNxVec3(unk60);
 desc.maxForce = unk70; desc.maxTorque = unk74; desc.jointFlags |= (unk78 == 1);
 desc.xMotion = (NxD6JointMotion)ToNxD6JointMotion(&unkA0);
 desc.yMotion = (NxD6JointMotion)ToNxD6JointMotion(&unkA4);
 desc.zMotion = (NxD6JointMotion)ToNxD6JointMotion(&unkA8);
 desc.swing1Motion = (NxD6JointMotion)ToNxD6JointMotion(&unkAC);
 desc.swing2Motion = (NxD6JointMotion)ToNxD6JointMotion(&unkB0);
 desc.twistMotion = (NxD6JointMotion)ToNxD6JointMotion(&unkB4);
 desc.linearLimit = ToNxJointLimitSoftDesc(unkB8);
 desc.swing1Limit = ToNxJointLimitSoftDesc(unkC8);
 desc.swing2Limit = ToNxJointLimitSoftDesc(unkD8);
 desc.twistLimit.low = ToNxJointLimitSoftDesc(unkE8);
 desc.twistLimit.high = ToNxJointLimitSoftDesc(unkF8);
 desc.xDrive = ToNxJointDriveDesc(unk108); desc.yDrive = ToNxJointDriveDesc(unk118); desc.zDrive = ToNxJointDriveDesc(unk128);
 desc.swingDrive = ToNxJointDriveDesc(unk138); desc.twistDrive = ToNxJointDriveDesc(unk148); desc.slerpDrive = ToNxJointDriveDesc(unk158);
 desc.drivePosition = ToNxVec3(unk170); desc.driveOrientation = ToNxQuat(unk180);
 desc.driveLinearVelocity = ToNxVec3(unk190); desc.driveAngularVelocity = ToNxVec3(unk1A0);
 desc.projectionMode = (NxJointProjectionMode)ToNxJointProjectionMode(&unk1B0);
 desc.projectionDistance = unk1B4; desc.projectionAngle = unk1B8; desc.gearRatio = unk1BC; desc.flags = GetFlags();
 if (!desc.isValid()) return 0;
 NxJoint* joint = scene->createJoint(desc);
 return new D6Joint(joint);
}

// From src/Physics/0x00836DD0_Physics_FixedJointPrototype_Clone.cpp
// FUNCTION: 0x00836DD0
JointPrototype* FixedJointPrototype::Clone()
{
    JointPrototype* result = new FixedJointPrototype(L"");
    CopyCommonFieldsTo(result);
    return result;
}
}

// From src/Physics/0x008372B0_Physics_PhysicsWorld_AddRadialImpulse.cpp
// FUNCTION: 0x008372B0
void Physics::PhysicsWorld::AddRadialImpulse(unsigned int index, const float* position, float magnitude, float radius)
{
    scenes[index]->AddRadialImpulse(position, magnitude, radius);
}
