// Candidate for 0x00819B90 Physics::PhysicsParticleActor::SetGlobalPose.

namespace Physics {

class PhysicsScene {
public:
    char pad0[0xac];
    bool unkAC;
    void MoveActorGlobalPose(void* actor, void* pose);
    void SetActorGlobalPose(void* actor, void* pose);
};

void* ToNxMat34(void* out, void* in);

class PhysicsParticleActor {
public:
    int unk0;
    PhysicsScene* unk4;
    void* unk8;
    void SetGlobalPose(void* pose);
};

}

// FUNCTION: 0x00819B90
void Physics::PhysicsParticleActor::SetGlobalPose(void* pose)
{
    int buf[12];
    if (unk4->unkAC) {
        void* m = ToNxMat34(buf, pose);
        unk4->MoveActorGlobalPose(unk8, m);
        return;
    }
    void* m = ToNxMat34(buf, pose);
    unk4->SetActorGlobalPose(unk8, m);
}
