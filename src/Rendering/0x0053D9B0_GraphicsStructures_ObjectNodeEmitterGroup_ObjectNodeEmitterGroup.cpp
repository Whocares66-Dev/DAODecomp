namespace std {
template<class T> struct vector {
    void _Tidy() throw();
    void VectorClear(int clear);
    ~vector() { _Tidy(); }
};
}

namespace Math {
class Sphere {
public:
    virtual ~Sphere() {}
    char pad[0x2c];
};
}

namespace Graphics {
class IAnimatableNode {
public:
    virtual ~IAnimatableNode();
};
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
};
class IRenderableNode {
public:
    virtual ~IRenderableNode();
    char pad[0x3c];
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
    virtual ~ObjectNode();
    char pad0[0x180 - 0x10];
};

class ObjectNodeEmitterGroup : public ObjectNode, public Graphics::IRenderableNode {
public:
    virtual ~ObjectNodeEmitterGroup();
    Math::Sphere bounds;
    char pad1[0x50];
    std::vector<unsigned int> emitters;
};
}

// FUNCTION: 0x0053D9B0
GraphicsStructures::ObjectNodeEmitterGroup::~ObjectNodeEmitterGroup()
{
    emitters.VectorClear(0);
}
