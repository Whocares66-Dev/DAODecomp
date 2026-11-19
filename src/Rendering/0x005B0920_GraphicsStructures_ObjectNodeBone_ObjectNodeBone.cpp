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
    char pad0[0x178 + 2 - 0x10];
};

class ObjectNodeBone : public ObjectNode {
public:
    __forceinline ObjectNodeBone(void* owner, void* blueprint) : ObjectNode(owner, blueprint) {}
};
}

__forceinline void* operator new(unsigned int, void* p) { return p; }
__forceinline void operator delete(void*, void*) {}

// FUNCTION: 0x005B0920
void* GraphicsStructures_ObjectNodeBone_ctor(void* where, void* owner, void* blueprint)
{
    GraphicsStructures::ObjectNodeBone* p = new (where) GraphicsStructures::ObjectNodeBone(owner, blueprint);
    return p;
}
