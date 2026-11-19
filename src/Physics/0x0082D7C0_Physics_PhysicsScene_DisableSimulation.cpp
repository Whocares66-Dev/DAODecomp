// Candidate for 0x0082D7C0 Physics::PhysicsScene::DisableSimulation. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Physics {
class PhysicsScene {
public:
    int pad0[0x2B];   // +0x00 .. +0xAB
    bool unkAC;       // +0xAC
    void DisableSimulation();
};
}

// FUNCTION: 0x0082D7C0
void Physics::PhysicsScene::DisableSimulation()
{
    this->unkAC = false;
}
