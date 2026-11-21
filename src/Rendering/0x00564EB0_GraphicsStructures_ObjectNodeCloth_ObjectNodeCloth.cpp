#include <xmmintrin.h>

__forceinline void* operator new(unsigned int, void* p) throw() { return p; }
__forceinline void operator delete(void*, void*) throw() {}

namespace std {
template<class T> class vector {
public:
    vector() {}
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
    int pad0[4];
};
template<> vector<unsigned int>::vector(unsigned int count) throw();
}

namespace ECBase { template<class T> class ECDynArray { public: ECDynArray(unsigned int); ~ECDynArray(); int pad[4]; }; }
struct Elem8 { int a,b; };

namespace Math {

class Matrix4x4f {
public:
    static void* GetIdentity();
    __m128 data[4];
    __forceinline Matrix4x4f() { __m128* p = (__m128*)GetIdentity(); data[0]=p[0]; data[1]=p[1]; data[2]=p[2]; data[3]=p[3]; }
};

class Sphere {
public:
    Sphere();
    virtual ~Sphere();
    char pad0[0x2c];
};

}

class Stub {
public:
    void* ClearDword_0x0() throw();
};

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
    __forceinline IRenderableNode() throw() : unk18c(-1), items(0), umbraBlock(0), flags(0x20000), unk1a8(-1) {}
    struct Data { int a, b; __forceinline Data() throw() { reinterpret_cast<Stub*>(this)->ClearDword_0x0(); } } data;
    int unk18c;
    std::vector<unsigned int> items;
    void* umbraBlock;
    unsigned int flags;
    int unk1a8;
};

}

class EclipseGame {
public:
    static EclipseGame* Get();
    int pad0[0x258 / 4];
    unsigned char unk258;
};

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
    LightState();
    int pad0[0x220 / 4];
};

}

namespace GraphicsStructures {

class ClothWind {
public:
    ClothWind();
    ~ClothWind() { ReleaseSampler(); }
    void ReleaseSampler();
    int pad0[0xd0 / 4];
};

class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode, public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    ObjectNode(void* owner, void* blueprint);
    virtual ~ObjectNode();
    void ReleaseDrawBatch();
private:
    int pad0[(0x180 - 0x10) / 4];
};

class ObjectNodeCloth : public GraphicsStructures::ObjectNode, public Graphics::IRenderableNode {
public:
    ObjectNodeCloth(void* owner, void* blueprint);
    virtual ~ObjectNodeCloth();
    static float s_updateDistanceSq;
private:
    int padBeforeLight;
    Renderer::LightState lightState;
    bool unk3d0;
    char pad5[3];
    Physics::PhysicsCloth* physicsCloth;
    int restMesh;
    bool tearable;
    char pad1[3];
    std::vector<Elem8> uvRanges;
    void* vertexDeclaration;
    int pad2[(0x400 - 0x3f4) / 4];
    Math::Matrix4x4f matrixA;
    unsigned int vertexStride;
    bool unk444;
    bool unk445;
    bool simulateGate;
    bool simulationEnabled;
    bool unk448;
    char pad3[0x450 - 0x449];
    Math::Sphere sphere;
    int unk480;
    int unk484;
    int unk488;
    int unk48c;
    bool unk490;
    unsigned int windSpace;
    char pad4[0x4a0 - 0x498];
    ClothWind wind;
    Math::Matrix4x4f matrixB;
    bool unk5b0;
    bool unk5b1;
    float unk5b4;
};

}

// FUNCTION: 0x00564EB0
GraphicsStructures::ObjectNodeCloth::ObjectNodeCloth(void* owner, void* blueprint)
    : ObjectNode(owner, blueprint), unk3d0(false), physicsCloth(0), restMesh(0), tearable(false), uvRanges(0), vertexDeclaration(0), vertexStride(0), unk444(false), unk445(false), simulateGate(true), simulationEnabled(true), unk448(false), unk480(0), unk484(0), unk488(0), unk48c(0), unk490(false), windSpace(1), unk5b0(false), unk5b1(false), unk5b4(0.0f)
{
    if (EclipseGame::Get() != 0) {
        if (EclipseGame::Get()->unk258 != 0) {
            s_updateDistanceSq = 2147483648.0f;
        }
    }
}
