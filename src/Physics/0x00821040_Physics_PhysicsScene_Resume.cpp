// Candidate for 0x00821040 Physics::PhysicsScene::Resume. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Physics {
class PhysicsScene {
public:
    int pad0[0x2A];           // +0x00 .. +0xA7
    short pad1;               // +0xA8
    short pad2;               // +0xAA
    char pad3;                // +0xAC
    bool muteActorPoseErrors; // +0xAD
    void Resume();
};
}

// FUNCTION: 0x00821040
void Physics::PhysicsScene::Resume()
{
    muteActorPoseErrors = false;
}
