// Candidate for 0x00568F30 GraphicsStructures::ObjectNodeEmitterTarget::ClearAttachDependency. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
struct Dependency;

class ObjectNodeEmitterTarget {
public:
    int pad0[0x180 / 4];
    Dependency* followDependency;
    void ClearAttachDependency();
};
}

// FUNCTION: 0x00568F30
void GraphicsStructures::ObjectNodeEmitterTarget::ClearAttachDependency()
{
    followDependency = 0;
}
