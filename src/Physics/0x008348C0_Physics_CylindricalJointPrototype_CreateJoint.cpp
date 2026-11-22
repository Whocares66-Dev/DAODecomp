#ifndef WIN32
#define WIN32
#endif
#include <string.h>
namespace nx_header_workaround {
#include <NxMat34.h>
}
#include <NxFoundation.h>
#include <NxJointDesc.h>
// SDK 2.8.1's cylindrical descriptor has no extra fields. The executable's
// vtable uses NxJointDesc::setToDefault directly; retain that inherited slot
// instead of the SDK header's redundant forwarding override.
#ifndef NX_PHYSICS_NXSLIDINGJOINTDESC
#define NX_PHYSICS_NXSLIDINGJOINTDESC
class NxCylindricalJointDesc : public NxJointDesc {
public:
    NX_INLINE NxCylindricalJointDesc() : NxJointDesc(NX_JOINT_CYLINDRICAL) {
        setToDefault();
    }
    NX_INLINE bool isValid() const { return NxJointDesc::isValid(); }
};
#endif
#include "Physics/Joint.h"

struct Vec3 { float x, y, z, w; };

namespace Physics {
NxVec3 ToNxVec3(const Vec3& v);

class CylindricalJoint : public Joint {
public:
    __forceinline CylindricalJoint(void* owner) : Joint(owner) {}
    virtual ~CylindricalJoint();
};
}

// Stand-in for the object behind the two stack arguments: slot 0x70 gives its NxActor.
namespace Physics {
class PhysicsActor {
public:
    virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
    virtual void unk10(); virtual void unk14(); virtual void unk18(); virtual void unk1C();
    virtual void unk20(); virtual void unk24(); virtual void unk28(); virtual void unk2C();
    virtual void unk30(); virtual void unk34(); virtual void unk38(); virtual void unk3C();
    virtual void unk40(); virtual void unk44(); virtual void unk48(); virtual void unk4C();
    virtual void unk50(); virtual void unk54(); virtual void unk58(); virtual void unk5C();
    virtual void unk60(); virtual void unk64(); virtual void unk68(); virtual void unk6C();
    virtual NxActor* GetNxActor(unsigned int which);
    int pad4;
    void* holder;   // +8
};
}

#include "Graphics/IMemoryFootprint.h"

namespace Physics {
class JointPrototype : public Graphics::IMemoryFootprint {
public:
    virtual ~JointPrototype();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual Joint* CreateJoint(PhysicsActor* a, PhysicsActor* b) = 0;
    virtual void* Clone() = 0;
};

class CylindricalJointPrototype : public Physics::JointPrototype {
public:
    virtual ~CylindricalJointPrototype();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual Joint* CreateJoint(PhysicsActor* a, PhysicsActor* b);
    virtual void* Clone();
    int pad0[3];
    Vec3 unk10;
    Vec3 unk20;
    Vec3 unk30;
    Vec3 unk40;
    Vec3 unk50;
    Vec3 unk60;
    float unk70;
    float unk74;
    char unk78;
};
}

// FUNCTION: 0x008348C0
Physics::Joint* Physics::CylindricalJointPrototype::CreateJoint(PhysicsActor* a, PhysicsActor* b)
{
    NxCylindricalJointDesc desc;
    NxActor* actor0 = a->GetNxActor(0);
    NxActor* actor1 = b->GetNxActor(0);
    void* holder = a->holder;
    NxScene* scene = *(NxScene**)((char*)holder + 0x24);
    desc.actor[0] = actor0;
    desc.actor[1] = actor1;
    desc.localNormal[0] = ToNxVec3(this->unk10);
    desc.localNormal[1] = ToNxVec3(this->unk20);
    desc.localAxis[0] = ToNxVec3(this->unk30);
    desc.localAxis[1] = ToNxVec3(this->unk40);
    desc.localAnchor[0] = ToNxVec3(this->unk50);
    desc.localAnchor[1] = ToNxVec3(this->unk60);
    desc.maxForce = this->unk70;
    desc.maxTorque = this->unk74;
    desc.jointFlags |= (this->unk78 == 1);

    if (!desc.isValid()) return 0;

    NxJoint* owner = scene->createJoint(desc);
    return new Physics::CylindricalJoint(owner);
}
