namespace std {
template<class T> class vector {
public:
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
    int pad0[4];
};
}

namespace Physics {

class PhysicsCloth {
public:
    void ClearStatic();
    int pad0[5];
    int unk14;
};

class ISimulatableNode {
public:
    virtual ~ISimulatableNode();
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
    int pad0[0x24 / 4];
};

}

namespace FacialAnimation {

class IFaceAnimatableNode {
public:
    virtual ~IFaceAnimatableNode();
};

}

namespace Renderer {

class LightState {
public:
    ~LightState();
    int pad0[0x224 / 4];
};

}

namespace Math {

class Sphere {
public:
    virtual ~Sphere() {}
    int pad0[(0x50 - 4) / 4];
};

}

namespace GraphicsStructures {

class ClothWind {
public:
    ~ClothWind() { ReleaseSampler(); }
    void ReleaseSampler();
    int pad0[0xd0 / 4];
};

class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode, public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    virtual ~ObjectNode();
    void ReleaseDrawBatch();
private:
    int pad0[(0x180 - 0x10) / 4];
};

class ObjectNodeCloth : public GraphicsStructures::ObjectNode, public Graphics::IRenderableNode {
public:
    virtual ~ObjectNodeCloth();
    void ReleaseRenderBuffers();
    void FreeVertexDeclaration();
private:
    int pad0[(0x1b0 - 0x1a8) / 4];
    Renderer::LightState lightState;
    Physics::PhysicsCloth* physicsCloth;
    int restMesh;
    bool tearable;
    char pad1[3];
    std::vector<void*> uvRanges;
    int pad2[(0x450 - 0x3f0) / 4];
    Math::Sphere sphere;
    ClothWind wind;
    int pad3[(0x5c0 - 0x570) / 4];
};

}

// FUNCTION: 0x00564810
GraphicsStructures::ObjectNodeCloth::~ObjectNodeCloth()
{
    if (physicsCloth != 0) {
        physicsCloth->unk14 = 0;
    }
    ReleaseRenderBuffers();
    FreeVertexDeclaration();
    ObjectNode::ReleaseDrawBatch();
}
