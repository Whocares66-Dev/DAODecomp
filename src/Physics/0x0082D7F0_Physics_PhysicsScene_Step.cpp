// Candidate for 0x0082D7F0 Physics::PhysicsScene::Step. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Physics {
class PhysicsScene {
public:
    virtual void Step();
    void Simulate();
    void FetchResults();
};
}

// FUNCTION: 0x0082D7F0
namespace Physics {
void PhysicsScene::Step()
{
    Simulate();
    FetchResults();
}
}
