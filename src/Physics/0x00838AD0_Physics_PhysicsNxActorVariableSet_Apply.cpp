#include <math.h>

#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>

namespace Physics {

class PhysicsObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20(NxQuat* q);
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30(NxQuat* q);
};

struct VariableSetValues {
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    float unk24;
    float unk28;
    float unk2C;
    float unk30;
    float unk34;
};

template<class T>
class PhysicsNxActorVariableSet {
public:
    bool ShouldSkipApply();
    void MuteErrors();
    void UnmuteErrors();
    void Apply();
    virtual ~PhysicsNxActorVariableSet() {}
    PhysicsObject* unk4;
    VariableSetValues vals;
    bool unk38;
    bool unk39;
};

}

// FUNCTION: 0x00838AD0
template<>
void Physics::PhysicsNxActorVariableSet<NxQuat>::Apply()
{
    if (!ShouldSkipApply()) {
        MuteErrors();
        NxQuat r;
        NxQuat q;
        unk4->vf30(&q);
        r.x = vals.unk8 * q.w + vals.unk14 * q.x + vals.unkC * q.z - vals.unk10 * q.y;
        r.y = vals.unkC * q.w + vals.unk14 * q.y + vals.unk10 * q.x - vals.unk8 * q.z;
        r.z = vals.unk14 * q.z + vals.unk10 * q.w + vals.unk8 * q.y - vals.unkC * q.x;
        r.w = vals.unk14 * q.w - vals.unk8 * q.x - vals.unkC * q.y - vals.unk10 * q.z;
        q.x = r.x;
        q.y = r.y;
        q.z = r.z;
        q.w = r.w;
        float len = (float)sqrt(q.y*q.y + r.x*r.x + q.z*q.z + q.w*q.w);
        if (len != 0.0f) {
            len = 1.0f / len;
            q.x = *(volatile float*)&r.x * len;
            q.y = *(volatile float*)&r.y * len;
            q.z = *(volatile float*)&r.z * len;
            q.w = r.w * len;
        }
        unk4->vf20(&q);
        UnmuteErrors();
    }
}
