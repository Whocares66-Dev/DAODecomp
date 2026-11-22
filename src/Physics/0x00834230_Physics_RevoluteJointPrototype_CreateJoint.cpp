#include "Physics/Joint.h"  // verified class header (tools/adopt.py)
#ifndef WIN32
#define WIN32
#endif
#define NxMat34 DaoUnusedMat34
#include "NxMat34.h"
#undef NxMat34
#include <NxPhysics.h>
struct Vec3 { float x,y,z,w; };
struct V3 { float x,y,z; };
namespace Physics {
class PhysicsActor { public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual NxActor* GetNxActor(unsigned int);
 int unk4; void* unk8;
};

class RevoluteJoint : public Joint { public: RevoluteJoint(void* p):Joint(p) {} virtual ~RevoluteJoint(); };
NxVec3 ToNxVec3(const Vec3&);
NxJointLimitDesc ToNxJointLimitDesc(const V3&);
NxMotorDesc ToNxMotorDesc(const V3&);
int ToNxJointProjectionMode(int*);
class RevoluteJointPrototype { public:
 char pad0[0x10]; Vec3 unk10,unk20,unk30,unk40,unk50,unk60; float unk70,unk74; char unk78; char pad79[0x27]; V3 a,b,motor,spring; float unkD0,unkD4; unsigned int unkD8; int unkDC;
 unsigned int GetFlags(); Joint* CreateJoint(PhysicsActor*,PhysicsActor*);
};
}
// FUNCTION: 0x00834230
Physics::Joint* Physics::RevoluteJointPrototype::CreateJoint(PhysicsActor* a0, PhysicsActor* a1)
{
 NxRevoluteJointDesc desc;
 NxActor* actor0 = a0->GetNxActor(0);
 NxActor* actor1 = a1->GetNxActor(0);
 void* owner = a0->unk8;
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
 desc.limit.low = ToNxJointLimitDesc(a);
 desc.limit.high = ToNxJointLimitDesc(b);
 desc.projectionDistance = unkD0;
 desc.projectionAngle = unkD4;
 desc.flags = GetFlags();
 desc.projectionMode = (NxJointProjectionMode)ToNxJointProjectionMode(&unkDC);
 desc.spring = *(NxSpringDesc*)&ToNxVec3(*(Vec3*)&spring);
 desc.motor = ToNxMotorDesc(motor);
 if (!desc.isValid()) return 0;
 NxJoint* joint = scene->createJoint(desc);
 RevoluteJoint* result = new RevoluteJoint(joint); return result;
}

