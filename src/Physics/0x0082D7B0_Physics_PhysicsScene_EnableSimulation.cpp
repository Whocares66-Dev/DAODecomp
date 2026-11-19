// Candidate for 0x0082D7B0 Physics::PhysicsScene::EnableSimulation. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Physics {
class PhysicsScene {
public:
    void EnableSimulation();
    int pad0[0x2B];
    bool unkAC;
};
}

// FUNCTION: 0x0082D7B0
namespace Physics {
void PhysicsScene::EnableSimulation()
{
    this->unkAC = true;
}
}
