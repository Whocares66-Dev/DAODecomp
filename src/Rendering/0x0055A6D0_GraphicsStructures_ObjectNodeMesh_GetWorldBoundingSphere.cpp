#include <xmmintrin.h>
#include "Math/Sphere.h"  // verified class header (tools/adopt.py)
// Keep the dependency declarations from the verified headers distinct.
#define Vector4f ObjectNodeVector4f
#define Sphere ObjectNodeSphere
#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
#undef Sphere
#undef Vector4f
#define Vector4f AABBVector4f
#include "Math/AABB.h"  // verified class header (tools/adopt.py)
#undef Vector4f
inline Math::CollisionObject::~CollisionObject() {}
inline Math::AABB::AABB() { min.x=0.0; min.y=0.0; min.z=0.0; max.x=0.0; max.y=0.0; max.z=0.0; center.x=0.0; center.y=0.0; center.z=0.0; }
// Integer storage keeps the legacy function's original stack-protector behavior.
struct __declspec(align(16)) BoundsStorage {
    int storage[sizeof(Math::AABB)/sizeof(int)];
    __forceinline BoundsStorage() { new (storage) Math::AABB; }
    __forceinline ~BoundsStorage() { reinterpret_cast<Math::AABB*>(storage)->Math::AABB::~AABB(); }
};
class Transformable { public: void TransformPositionInPlace(float*); };
namespace Graphics {
class IRenderableNode { public: virtual void vf0(); virtual void vf4(); virtual float* GetWorldMatrix(); };
}
namespace GraphicsStructures {
class ObjectNodeMesh : public ObjectNode {
public:
    virtual unsigned char GetMeshChunkFlag_0x1D0();
    virtual void GetBounds(void*, void*);
    unsigned char GetWorldBoundingSphere(void* sphere);
};
}
// FUNCTION: 0x0055A6D0
unsigned char GraphicsStructures::ObjectNodeMesh::GetWorldBoundingSphere(void* sphere)
{
    Graphics::IRenderableNode* render = reinterpret_cast<Graphics::IRenderableNode*>(this);

    if (reinterpret_cast<ObjectNode*>(reinterpret_cast<char*>(this)-0x180)->boundSphere) {
        *static_cast<Math::Sphere*>(sphere) = *reinterpret_cast<Math::Sphere*>(reinterpret_cast<ObjectNode*>(reinterpret_cast<char*>(this)-0x180)->boundSphere);
    } else {
        BoundsStorage aabb;
        reinterpret_cast<ObjectNodeMesh*>(reinterpret_cast<char*>(this)-0x180)->GetBounds(sphere, &aabb);
        float* matrix = render->GetWorldMatrix();
        static_cast<Transformable*>(sphere)->TransformPositionInPlace(matrix);
    }
    return 1;
}



