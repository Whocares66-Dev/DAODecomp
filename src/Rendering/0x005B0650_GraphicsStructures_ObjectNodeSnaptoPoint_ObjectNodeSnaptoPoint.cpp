#include <new>

namespace Graphics {
class IAnimatableNode {
public:
    virtual ~IAnimatableNode() {}
};
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Physics {
class ISimulatableNode {
public:
    virtual ~ISimulatableNode() {}
};
}

namespace FacialAnimation {
class IFaceAnimatableNode {
public:
    virtual ~IFaceAnimatableNode() {}
};
}

namespace GraphicsStructures {
class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode, public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    ObjectNode(void* owner, void* blueprint);
    virtual void GetMemoryFootprint(int* a, int* b);
};

class ObjectNodeSnaptoPoint : public ObjectNode {
public:
    ObjectNodeSnaptoPoint(void* owner, void* blueprint) : ObjectNode(owner, blueprint) {}
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* shared);
    static void* Create(void* where, void* owner, void* blueprint);
};
}

// FUNCTION: 0x005B0650
void* GraphicsStructures::ObjectNodeSnaptoPoint::Create(void* where, void* owner, void* blueprint)
{
    void* result = 0;
    void* p = where;
    result = new (where) GraphicsStructures::ObjectNodeSnaptoPoint(owner, blueprint);
    return result;
}
