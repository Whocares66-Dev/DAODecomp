// Candidate for 0x005B2720 GraphicsStructures::ObjectNodeTerrain::ObjectNodeTerrain.

#include "Math/Sphere.h"
#include "Graphics/IAnimatableNode.h"
#include "Graphics/IMemoryFootprint.h"

// The light registers and node transforms use different vector declarations.
#define Vector4f LightRegisterVector4f
#include <vector>
// LightState.h still declares its own std::vector; keep it apart from the real one.
#define vector LightStateVector
#include "Renderer/LightState.h"
#undef vector
#undef Vector4f

// ObjectNode carries partial declarations for its aligned transforms and bounds.
#define Matrix4x4f NodeMatrix4x4f
#define Vector4f NodeVector4f
#define Sphere NodeSphere
#include "GraphicsStructures/ObjectNode.h"
#undef Sphere
#undef Vector4f
#undef Matrix4x4f

class ResourceHandle;
template<> Multithreading::SynchSafePointer<ResourceHandle>::~SynchSafePointer();

class Stub {
public:
    void* ClearDword_0x0();
    char pad[8];
};

namespace Graphics {
class IRenderableNode {
public:
    __forceinline IRenderableNode() {
        stub4.ClearDword_0x0();
        stamp = -1;
        ((ECBase::ECDynArray<unsigned int>*)items)->ECBase::ECDynArray<unsigned int>::ECDynArray(0);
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

// The complete constructor initializes the LightState and shared register arrays.
namespace TerrainStorage {
struct __declspec(align(16)) LightState {
    unsigned storage[sizeof(Renderer::LightState)/sizeof(unsigned)];
    __forceinline LightState() { value().LightState_Complete(); }
    __forceinline ~LightState() { value().~LightState(); }
    Renderer::LightState& value() { return *reinterpret_cast<Renderer::LightState*>(storage); }
};
}

namespace GraphicsStructures {
class IObjectNodeTerrain : public Graphics::IRenderableNode {
public:
    __forceinline IObjectNodeTerrain() {}
    virtual ~IObjectNodeTerrain() {}
};

class ObjectNodeTerrain : public ObjectNode, public IObjectNodeTerrain {
public:
    ObjectNodeTerrain(void* owner, void* blueprint);
    virtual ~ObjectNodeTerrain();
    virtual void CollectResourceFootprint(void*);
    virtual void GetMemoryFootprint(int*,int*);
    Multithreading::SynchSafePointer<ResourceHandle> synch1ac;
    int unk1b4;
    int unk1b8;
    ECBase::ECString s1bc;
    ECBase::ECString s1d8;
    ECBase::ECString s1f4;
    Math::Sphere sphere210;
    unsigned char flag240;
    char pad240[0xf];
    TerrainStorage::LightState light250;
};
}

// FUNCTION: 0x005B2720
GraphicsStructures::ObjectNodeTerrain::ObjectNodeTerrain(void* owner, void* blueprint)
    : ObjectNode((Object*)owner, (ObjectNodeBlueprint*)blueprint), synch1ac(0)
{
    unk1b4 = 0;
    unk1b8 = 0;
    flag240 = 0;
}
