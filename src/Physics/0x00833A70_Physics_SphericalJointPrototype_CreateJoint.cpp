// The spherical header omits the construction members used by this factory.
// Joint.h supplies their ABI, but also defines both base classes independently.
class NxJoint;
#include "Physics/IPhysicsJoint.h"
#define Joint() Joint(); Joint(void* owner); NxJoint* nxJoint
#define ScalarDelete(flags) ScalarDelete(flags); SphericalJoint(void* joint)
#include "Physics/SphericalJoint.h"  // verified class header (tools/adopt.py)
#undef ScalarDelete
#undef Joint
inline Physics::SphericalJoint::SphericalJoint(void* joint) : Joint(joint) {}
#ifndef WIN32
#define WIN32
#endif
#define NxMat34 DaoUnusedMat34
#include "NxMat34.h"
#undef NxMat34
#include <NxPhysics.h>
struct Vec3 { float x,y,z,w; };
namespace Physics {
class PhysicsActor {
public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual NxActor* GetNxActor(unsigned int);
 int unk4; void* unk8;
};

NxVec3 ToNxVec3(const Vec3&);
NxJointLimitDesc ToNxJointLimitDesc(const float*);
int ToNxJointProjectionMode(int*);
class SphericalJointPrototype {
public:
 char pad0[0x10]; Vec3 unk10,unk20,unk30,unk40,unk50,unk60; float unk70,unk74; char unk78; char pad79[0x27]; Vec3 unkA0; float unkB0; float unkB4[3],unkC0[3],unkCC[3]; float unkD8[3],unkE4[3],unkF0[3]; unsigned int flags; int unk100;
 unsigned int GetFlags(); Joint* CreateJoint(PhysicsActor*, PhysicsActor*);
};
}
// FUNCTION: 0x00833A70
Physics::Joint* Physics::SphericalJointPrototype::CreateJoint(PhysicsActor* a, PhysicsActor* b)
{
 NxSphericalJointDesc desc;
 NxActor* actor0 = a->GetNxActor(0);
 NxActor* actor1 = b->GetNxActor(0);
 void* owner = a->unk8;
 NxScene* scene = *(NxScene**)((char*)owner + 0x24);
 desc.actor[0] = actor0;
 desc.actor[1] = actor1;
 desc.localNormal[0] = ToNxVec3(unk10);
 desc.localNormal[1] = ToNxVec3(unk20);
 desc.localAxis[0] = ToNxVec3(unk30);
 desc.localAxis[1] = ToNxVec3(unk40);
 desc.localAnchor[0] = ToNxVec3(unk50);
 desc.localAnchor[1] = ToNxVec3(unk60);
 desc.maxForce = unk70;
 desc.maxTorque = unk74;
 desc.jointFlags |= (unk78 == 1);
 desc.swingAxis = ToNxVec3(unkA0);
 desc.projectionDistance = unkB0;

 desc.twistLimit.low = ToNxJointLimitDesc(unkB4);
 desc.twistLimit.high = ToNxJointLimitDesc(unkC0);
 desc.swingLimit = ToNxJointLimitDesc(unkCC);
 desc.twistSpring = *(NxSpringDesc*)&ToNxVec3(*(Vec3*)unkD8);
 desc.swingSpring = *(NxSpringDesc*)&ToNxVec3(*(Vec3*)unkE4);
 desc.jointSpring = *(NxSpringDesc*)&ToNxVec3(*(Vec3*)unkF0);
 desc.flags = GetFlags();
 desc.projectionMode = (NxJointProjectionMode)ToNxJointProjectionMode(&unk100);
 if (!desc.isValid()) return 0;
 NxJoint* joint = scene->createJoint(desc);
 return new SphericalJoint(joint);
}

