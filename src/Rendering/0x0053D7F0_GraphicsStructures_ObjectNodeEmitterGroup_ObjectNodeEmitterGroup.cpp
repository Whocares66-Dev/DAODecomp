namespace std {
template<class T> struct vector {
    void _Tidy() throw();
    vector(int n = 0);
    ~vector() { _Tidy(); }
};
}

namespace Stub {
class Folded {
public:
    void* ClearDword_0x0();
};
}

namespace Math {
class Sphere {
public:
    Sphere();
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
    IRenderableNode() {
        ((Stub::Folded*)((char*)this + 4))->ClearDword_0x0();
        *(int*)((char*)this + 0xc) = -1;
        ((std::vector<unsigned int>*)((char*)this + 0x10))->std::vector<unsigned int>::vector(0);
        *(int*)((char*)this + 0x20) = 0;
        *(int*)((char*)this + 0x24) = 0x20000;
        *(int*)((char*)this + 0x28) = -1;
    }
    virtual ~IRenderableNode();
    char pad0[0x28];
    int unk2C;
    char pad1[0x10];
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

struct EmitterZeroHead {
    EmitterZeroHead() {
        x = 0.0;
        y = 0.0;
        z = 0.0;
    }
    float x, y, z, w;
};

struct EmitterBlock {
    EmitterBlock() {
        *(float*)((char*)this + 0x00) = 0.0;
        *(float*)((char*)this + 0x04) = 0.0;
        *(float*)((char*)this + 0x08) = 0.0;
        *(float*)((char*)this + 0x10) = 0.0;
        *(float*)((char*)this + 0x14) = 0.0;
        *(float*)((char*)this + 0x18) = 0.0;
        *(float*)((char*)this + 0x1c) = 1.0f;
        *(float*)((char*)this + 0x20) = 0.0;
        *(float*)((char*)this + 0x24) = 0.0;
        *(float*)((char*)this + 0x28) = 0.0;
        *(float*)((char*)this + 0x30) = 0.0;
        *(float*)((char*)this + 0x34) = 0.0;
        *(float*)((char*)this + 0x38) = 0.0;
        ((std::vector<unsigned int>*)((char*)this + 0x40))->std::vector<unsigned int>::vector(0);
    }
    ~EmitterBlock() {}
    char pad[0x50];
};

struct GroupBounds { Math::Sphere bounds; GroupBounds(int) {} };

class ObjectNodeEmitterGroup : public ObjectNode, public Graphics::IRenderableNode {
public:
    ObjectNodeEmitterGroup(void* owner, void* blueprint);
    virtual ~ObjectNodeEmitterGroup();
    GroupBounds bounds;
    EmitterZeroHead head;
    EmitterBlock block;
};
}

// FUNCTION: 0x0053D7F0
GraphicsStructures::ObjectNodeEmitterGroup::ObjectNodeEmitterGroup(void* owner, void* blueprint)
    : ObjectNode(owner, blueprint), bounds((unk2C = 0, 0))
{
}
