// Candidate for 0x005B2720 GraphicsStructures::ObjectNodeTerrain::ObjectNodeTerrain.

class ResourceHandle;

namespace Renderer {
class LightState {
public:
    LightState() { LightState_Complete(); }
    void LightState_Complete();
    ~LightState();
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

class Stub {
public:
    void* ClearDword_0x0();
    char pad[8];
};

namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
template<class T>
struct vector {
    vector(int);
    int pad[4];
};
}

namespace Multithreading {
template<class T>
class SynchSafePointer {
public:
    SynchSafePointer(void* object);
    ~SynchSafePointer();
    char pad[8];
};
}

namespace Graphics {
class IAnimatableNode {
public:
    virtual ~IAnimatableNode() {}
};

class ISimulatableNode {
public:
    virtual ~ISimulatableNode() {}
};

class IFaceAnimatableNode {
public:
    virtual ~IFaceAnimatableNode() {}
};

class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
};

class IRenderableNode {
public:
    IRenderableNode() {
        stub4.ClearDword_0x0();
        stamp = -1;
        ((std::vector<unsigned int>*)items)->std::vector<unsigned int>::vector(0);
        umbraBlock = 0;
        flags = 0x20000;
        field28 = -1;
    }
    virtual ~IRenderableNode();
    Stub stub4;
    int stamp;
    int items[4];
    void** umbraBlock;
    unsigned int flags;
    int field28;
};
}

namespace GraphicsStructures {
class ObjectNode : public Graphics::IAnimatableNode, public Graphics::ISimulatableNode, public Graphics::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    ObjectNode(void* owner, void* blueprint);
    virtual ~ObjectNode();
    char pad[0x180 - 0x10];
};

class IObjectNodeTerrain : public Graphics::IRenderableNode {
public:
    virtual ~IObjectNodeTerrain() {}
};

class ObjectNodeTerrain : public ObjectNode, public IObjectNodeTerrain {
public:
    ObjectNodeTerrain(void* owner, void* blueprint);
    virtual ~ObjectNodeTerrain();
    Multithreading::SynchSafePointer<ResourceHandle> synch1ac;
    int unk1b4;
    int unk1b8;
    std::wstring s1bc;
    std::wstring s1d8;
    std::wstring s1f4;
    Math::Sphere sphere210;
    unsigned char flag240;
    char pad240[0xf];
    Renderer::LightState light250;
};
}

// FUNCTION: 0x005B2720
GraphicsStructures::ObjectNodeTerrain::ObjectNodeTerrain(void* owner, void* blueprint)
    : ObjectNode(owner, blueprint), synch1ac(0)
{
    unk1b4 = 0;
    unk1b8 = 0;
    flag240 = 0;
}
