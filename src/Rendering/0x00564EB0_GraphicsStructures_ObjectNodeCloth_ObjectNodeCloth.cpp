#include <vector>
#include <xmmintrin.h>
#include "Math/Sphere.h"
#define Vector4f MatrixVector4f
#include "Math/Matrix4x4f.h"
#define vector LightStateVector
#include "Renderer/LightState.h"
#undef vector
#undef Vector4f
#include "Physics/ISimulatableNode.h"
#include "FacialAnimation/IFaceAnimatableNode.h"
#include "Graphics/IAnimatableNode.h"
#include "Graphics/IMemoryFootprint.h"
#define vector ClothVector
#include "Physics/PhysicsCloth.h"
#undef vector

// Isolate the consolidated header's embedded dependency declarations.
#define Vector4f ObjectNodeVector4f
#define Matrix4x4f ObjectNodeMatrix4x4f
#define Sphere ObjectNodeSphere
#define PhysicsObject ObjectNodePhysicsObject
#define IFaceAnimatableNode ObjectNodeIFaceAnimatableNode
#include "GraphicsStructures/ObjectNode.h"
#undef IFaceAnimatableNode
#undef PhysicsObject
#undef Sphere
#undef Matrix4x4f
#undef Vector4f

namespace std { template<> vector<unsigned int>::vector(unsigned int count); }
struct Elem8 { int a,b; };
template<> std::vector<Elem8>::vector(size_type);
template<> __declspec(nothrow) void std::vector<unsigned int>::_Tidy();
template<> __declspec(nothrow) void std::vector<Elem8>::_Tidy();
__forceinline Math::Matrix4x4f& Math::Matrix4x4f::operator=(const Math::Matrix4x4f& src) {
    ((__m128*)this)[0]=((const __m128*)&src)[0];
    ((__m128*)this)[1]=((const __m128*)&src)[1];
    ((__m128*)this)[2]=((const __m128*)&src)[2];
    ((__m128*)this)[3]=((const __m128*)&src)[3];
    return *this;
}

class Stub {
public:
    void* ClearDword_0x0() throw();
};

namespace Physics {





}

namespace Graphics {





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



}

namespace GraphicsStructures {

class ClothWind {
public:
    ClothWind();
    ~ClothWind() { ReleaseSampler(); }
    void ReleaseSampler();
    int pad0[0xd0 / 4];
};



struct ClothLightState {
    unsigned storage[sizeof(Renderer::LightStateOwner) / sizeof(unsigned)];
    Renderer::LightState& value() { return *reinterpret_cast<Renderer::LightState*>(storage); }
    __forceinline ClothLightState() { value().LightState_Complete(); }
    __forceinline ~ClothLightState() { value().~LightState(); }
};

class ObjectNodeCloth : public GraphicsStructures::ObjectNode, public Graphics::IRenderableNode {
public:
    ObjectNodeCloth(void* owner, void* blueprint);
    virtual ~ObjectNodeCloth();
    virtual void UpdateWorldTransform(void*, void*, void*);
    virtual void CreatePhysicsActors(void*);
    virtual void CollectResourceFootprint(void*);
    virtual void Update();
    static float s_updateDistanceSq;
private:
    int padBeforeLight;
    ClothLightState lightState;
    bool unk3d0;
    char pad5[3];
    Physics::PhysicsCloth* physicsCloth;
    int restMesh;
    bool tearable;
    char pad1[3];
    std::vector<Elem8> uvRanges;
    void* vertexDeclaration;
    int pad2[(0x400 - 0x3f4) / 4];
    __declspec(align(16)) Math::Matrix4x4f matrixA;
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
    __declspec(align(16)) Math::Matrix4x4f matrixB;
    bool unk5b0;
    bool unk5b1;
    float unk5b4;
};

}

// FUNCTION: 0x00564EB0
GraphicsStructures::ObjectNodeCloth::ObjectNodeCloth(void* owner, void* blueprint)
    : ObjectNode((Object*)owner, (ObjectNodeBlueprint*)blueprint), unk3d0(false), physicsCloth(0), restMesh(0), tearable(false), uvRanges(0), vertexDeclaration(0), matrixA((const float*)Math::Matrix4x4f::GetIdentity()), vertexStride(0), unk444(false), unk445(false), simulateGate(true), simulationEnabled(true), unk448(false), unk480(0), unk484(0), unk488(0), unk48c(0), unk490(false), windSpace(1), matrixB((const float*)Math::Matrix4x4f::GetIdentity()), unk5b0(false), unk5b1(false), unk5b4(0.0f)
{
    if (EclipseGame::Get() != 0) {
        if (EclipseGame::Get()->unk258 != 0) {
            s_updateDistanceSq = 2147483648.0f;
        }
    }
}
