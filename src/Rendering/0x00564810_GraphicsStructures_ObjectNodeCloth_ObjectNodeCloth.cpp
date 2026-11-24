#include <vector>
// LightState.h still declares its own std::vector; keep it apart from the real one.
#define vector LightStateVector
#include "Renderer/LightState.h"  // verified class header (tools/adopt.py)
#undef vector
template<> __declspec(nothrow) void std::vector<void*>::_Tidy();
#include "Physics/ISimulatableNode.h"
#include "FacialAnimation/IFaceAnimatableNode.h"
#include "Graphics/IAnimatableNode.h"
#include "Graphics/IMemoryFootprint.h"
#define Vector4f SphereVector4f
#include "Math/Sphere.h"
#undef Vector4f

// PhysicsCloth carries its own unsigned footprint interface and actor vector.
#define vector ClothActorVector
#include "Physics/PhysicsCloth.h"
#undef vector

// ObjectNode embeds earlier declarations of its base interfaces and math types.
#define IFaceAnimatableNode ObjectNodeFaceAnimatable
#define PhysicsObject ObjectNodePhysicsObject
#define Vector4f ObjectNodeVector4f
#define Sphere ObjectNodeSphere
#define Matrix4x4f ObjectNodeMatrix4x4f
#include "GraphicsStructures/ObjectNode.h"
#undef Matrix4x4f
#undef Sphere
#undef Vector4f
#undef PhysicsObject
#undef IFaceAnimatableNode

inline Math::Sphere::~Sphere() {}

namespace Graphics {

class IRenderableNode {
public:
    virtual ~IRenderableNode();
    int pad0[0x24 / 4];
};

}

namespace GraphicsStructures {

class ClothWind {
public:
    ~ClothWind() { ReleaseSampler(); }
    void ReleaseSampler();
    int pad0[0xd0 / 4];
};

class ObjectNodeCloth : public GraphicsStructures::ObjectNode, public Graphics::IRenderableNode {
public:
    virtual ~ObjectNodeCloth();
    virtual void UpdateWorldTransform(void*, void*, void*);
    virtual void CreatePhysicsActors(void*);
    virtual void CollectResourceFootprint(void*);
    virtual void Update();
    void ReleaseRenderBuffers();
    void FreeVertexDeclaration();
private:
    int pad0[(0x1b0 - 0x1a8) / 4];
    Renderer::LightState lightState;
    int lightStatePadding[(0x224 - sizeof(Renderer::LightState)) / 4];
    Physics::PhysicsCloth* physicsCloth;
    int restMesh;
    bool tearable;
    char pad1[3];
    ECBase::ECDynArray<void*> uvRanges;
    int pad2[(0x450 - 0x3f0) / 4];
    Math::Sphere sphere;
    char spherePadding[0x20];
    ClothWind wind;
    int pad3[(0x5c0 - 0x570) / 4];
};

}

// FUNCTION: 0x00564810
GraphicsStructures::ObjectNodeCloth::~ObjectNodeCloth()
{
    if (physicsCloth != 0) {
        physicsCloth->simulatableNode = 0;
    }
    ReleaseRenderBuffers();
    FreeVertexDeclaration();
    ObjectNode::ReleaseDrawBatch();
}
