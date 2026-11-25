#include "Physics/PhysicsActor.h"
#include "Physics/SphericalJoint.h"  // verified class header (tools/adopt.py)
#ifndef WIN32
#define WIN32
#endif
#define NxMat34 DaoUnusedMat34
#include "NxMat34.h"
#undef NxMat34
#include <NxPhysics.h>
struct Vec3 { float x,y,z,w; };
namespace Physics {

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
 void* owner = a->scene;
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

