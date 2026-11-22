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
class Joint { public: Joint(void*); virtual ~Joint(); virtual void GetActors(); virtual void SetProperty(); void* unk4; };
class DistanceJoint : public Joint { public: DistanceJoint(void* p):Joint(p) {} virtual ~DistanceJoint(); };
NxVec3 ToNxVec3(const Vec3&);
class DistanceJointPrototype {
public:
 char pad0[0x10]; Vec3 unk10,unk20,unk30,unk40,unk50,unk60; float unk70,unk74; char unk78; char pad79[0x27]; float unkA0,unkA4; Vec3 v; unsigned int unkB4;
 unsigned int GetFlags(); Joint* CreateJoint(PhysicsActor*, PhysicsActor*);
};
}
// FUNCTION: 0x00834CA0
Physics::Joint* Physics::DistanceJointPrototype::CreateJoint(PhysicsActor* a, PhysicsActor* b)
{
 NxDistanceJointDesc desc;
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
 desc.maxDistance = unkA0;
 desc.minDistance = unkA4;
 desc.jointFlags |= (unk78 == 1);
 desc.spring = *(NxSpringDesc*)&ToNxVec3(v);
 desc.flags = GetFlags();
 if (!desc.isValid()) return 0;
 NxJoint* joint = scene->createJoint(desc);
 return new DistanceJoint(joint);
}






