// Candidate for 0x0052E350 GraphicsStructures::SpeedTreeInstance::DetachFromPhysicsScene. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class SpeedTreeInstance {
public:
    void ReleasePhysics();
    bool DetachFromPhysicsScene(void* scene);
};
}

// FUNCTION: 0x0052E350
bool GraphicsStructures::SpeedTreeInstance::DetachFromPhysicsScene(void* scene)
{
    ReleasePhysics();
    return true;
}
