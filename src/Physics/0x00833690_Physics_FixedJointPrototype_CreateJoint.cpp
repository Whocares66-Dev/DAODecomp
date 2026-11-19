#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>

struct Vec3 { float x, y, z; };

namespace Physics {
NxVec3 ToNxVec3(const Vec3& v);

class Joint {
public:
    Joint(void* owner);
    virtual ~Joint() {}
    void* field4;
};

class FixedJoint : public Joint {
public:
    FixedJoint(void* owner) : Joint(owner) {}
    virtual ~FixedJoint() {}
};

class FixedJointPrototype {
public:
    virtual ~FixedJointPrototype() {}
    Joint* CreateJoint(void* p1, void* p2);
    char pad4[0xc];
    Vec3 unk10; char pad1c[4];
    Vec3 unk20; char pad2c[4];
    Vec3 unk30; char pad3c[4];
    Vec3 unk40; char pad4c[4];
    Vec3 unk50; char pad5c[4];
    Vec3 unk60; char pad6c[4];
    float maxForce;
    float maxTorque;
    unsigned char flag78;
};
}

namespace Physics {
// FUNCTION: 0x00833690
Joint* FixedJointPrototype::CreateJoint(void* p1, void* p2)
{
    typedef NxActor* (__thiscall *GetActorFn)(void*, int);
    NxFixedJointDesc desc;
    NxActor* a0 = ((GetActorFn)(*(void***)p1)[28])(p1, 0);
    void* raw1 = ((GetActorFn)(*(void***)p2)[28])(p2, 0);
    char* mid = *(char**)((char*)p1 + 8);
    NxScene* scene = *(NxScene**)(mid + 0x24);
    desc.localNormal[0] = ToNxVec3(unk10);
    desc.localNormal[1] = ToNxVec3(unk20);
    desc.localAxis[0] = ToNxVec3(unk30);
    desc.localAxis[1] = ToNxVec3(unk40);
    desc.localAnchor[0] = ToNxVec3(unk50);
    desc.localAnchor[1] = ToNxVec3(unk60);
    desc.maxForce = maxForce;
    desc.maxTorque = maxTorque;
    desc.actor[0] = a0;
    desc.actor[1] = (NxActor*)raw1;
    desc.jointFlags |= (flag78 == 1);
    if (!desc.isValid())
        return 0;
    void* owner = scene->createJoint(desc);
    return new FixedJoint(owner);
}
}
