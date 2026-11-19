// Candidate for 0x00568F40 GraphicsStructures::ObjectNodeEmitterTarget::DeleteAttachDependency.

namespace GraphicsStructures {

class Dependency {
public:
    virtual ~Dependency();
};

class ObjectNodeEmitterTarget {
public:
    int pad0[0x180 / 4];
    Dependency* followDependency;
    void DeleteAttachDependency();
};
}

// FUNCTION: 0x00568F40
void GraphicsStructures::ObjectNodeEmitterTarget::DeleteAttachDependency()
{
    if (followDependency) {
        delete followDependency;
        followDependency = 0;
    }
}
