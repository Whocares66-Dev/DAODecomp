// Candidate for 0x00568F20 GraphicsStructures::ObjectNodeEmitterTarget::SetFollowObject. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
struct Dependency;

class ObjectNodeEmitterTarget {
public:
    int pad0[0x180 / 4];
    Dependency* followDependency;
    void SetFollowObject(Dependency* target);
};
}

// FUNCTION: 0x00568F20
void GraphicsStructures::ObjectNodeEmitterTarget::SetFollowObject(Dependency* target)
{
    followDependency = target;
}
