__forceinline void* operator new(unsigned int, void* p) { return p; }
__forceinline void operator delete(void*, void*) {}

namespace Graphics {
class IAnimatableNode {
public:
    virtual ~IAnimatableNode();
};
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
};
}

namespace Physics {
class ISimulatableNode {
public:
    virtual ~ISimulatableNode();
};
}

namespace FacialAnimation {
class IFaceAnimatableNode {
public:
    virtual ~IFaceAnimatableNode();
};
}

namespace GraphicsStructures {
class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode, public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    ObjectNode(void* owner, void* blueprint);
    virtual ~ObjectNode();
    char pad0[0x180 - 0x10];
};

class ObjectNodeEmitterTarget : public GraphicsStructures::ObjectNode {
public:
    __forceinline ObjectNodeEmitterTarget(void* owner, void* blueprint) : ObjectNode(owner, blueprint) {
        followDependency = 0;
    }
    virtual ~ObjectNodeEmitterTarget();
    void* followDependency;
};
}

struct Guard {
    ~Guard() {}
};

// FUNCTION: 0x005B0AE0
void* __cdecl CreateObjectNodeEmitterTarget(void* mem, void* owner, void* blueprint)
{
    return new (mem) GraphicsStructures::ObjectNodeEmitterTarget(owner, blueprint);
}
