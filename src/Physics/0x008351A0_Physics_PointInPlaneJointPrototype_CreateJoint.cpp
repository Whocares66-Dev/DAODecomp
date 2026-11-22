#ifndef WIN32
#define WIN32
#endif
#define NX_DISABLE_FLUIDS
#define NX_DISABLE_CLOTH
#define NX_DISABLE_SOFTBODY
#include <string.h>
namespace nx_header_workaround {
#include <NxMat34.h>
}
#include <NxFoundation.h>
#include <NxJointDesc.h>
// PhysX 2.8.1 descriptor, with the redundant forwarding override omitted.
// The inherited setToDefault is the implementation named by the executable.
#ifndef NX_PHYSICS_NXPOINTINPLANEJOINTDESC
#define NX_PHYSICS_NXPOINTINPLANEJOINTDESC
class NxPointInPlaneJointDesc : public NxJointDesc {
public:
 NX_INLINE NxPointInPlaneJointDesc() : NxJointDesc(NX_JOINT_POINT_IN_PLANE) { setToDefault(); }
 NX_INLINE bool isValid() const { return NxJointDesc::isValid(); }
};
#endif
#include "Physics/Joint.h"
struct Vec3 { float x,y,z,w; };
namespace Physics {
class PhysicsActor {
public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual NxActor* GetNxActor(unsigned int);
 int unk4; void* unk8;
};
NxVec3 ToNxVec3(const Vec3&);
class PointInPlaneJoint : public Joint { public: PointInPlaneJoint(void* p) : Joint(p) {} };
class PointInPlaneJointPrototype {
public:
 char pad0[0x10]; Vec3 unk10,unk20,unk30,unk40,unk50,unk60; float unk70,unk74; char unk78;
 Joint* CreateJoint(PhysicsActor*, PhysicsActor*);
};
}
// FUNCTION: 0x008351A0
Physics::Joint* Physics::PointInPlaneJointPrototype::CreateJoint(PhysicsActor* a, PhysicsActor* b)
{
 NxPointInPlaneJointDesc desc;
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
 if (!desc.isValid()) return 0;
 NxJoint* joint = scene->createJoint(desc);
 return new PointInPlaneJoint(joint);
}
