// Candidate for 0x00819B90 Physics::PhysicsParticleActor::SetGlobalPose.

#include "Physics/PhysicsScene.h"
namespace Physics {

NxMat34 ToNxMat34(const float* m);

class PhysicsParticleActor {
public:
    int unk0;
    PhysicsScene* unk4;
    NxActor* unk8;
    void SetGlobalPose(const float* pose);
};

}

// FUNCTION: 0x00819B90
void Physics::PhysicsParticleActor::SetGlobalPose(const float* pose)
{
    if (unk4->simulationEnabled) {
        unk4->MoveActorGlobalPose(unk8, ToNxMat34(pose));
        return;
    }
    unk4->SetActorGlobalPose(unk8, ToNxMat34(pose));
}
