// Candidate for 0x00819B60 Physics::PhysicsParticleActor::GetGlobalPose.

namespace Physics {

class NxActorStandIn {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void GetGlobalPose(float* outMat34);  // slot 9 (+0x24)
};

void* __cdecl FromNxMat34(void* outMatrix, void* nxMat34);

class PhysicsParticleActor {
public:
    int pad0[2];
    NxActorStandIn* unk8;
    void* GetGlobalPose(void* out);
};

}

// FUNCTION: 0x00819B60
void* Physics::PhysicsParticleActor::GetGlobalPose(void* out)
{
    float m[12];
    unk8->GetGlobalPose(m);
    FromNxMat34(out, m);
    return out;
}
