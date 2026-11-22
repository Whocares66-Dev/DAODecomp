#include <xmmintrin.h>
// Each header describes the vector layout used by its own class.
#define Matrix4x4f NodeMatrix4x4f
#define Vector4f NodeVector4f
#define Sphere NodeSphere
#include "GraphicsStructures/ObjectNode.h"
#undef Sphere
#undef Vector4f
#undef Matrix4x4f
#define Vector4f MatrixRow4f
#include "Math/Matrix4x4f.h"
#undef Vector4f
#define Vector4f SphereVector4f
#include "Math/Sphere.h"
#undef Vector4f
#include "Math/AABB.h"

__forceinline Math::Sphere::~Sphere() {}
__forceinline Math::Sphere::Sphere(const void* point, const void* r) : center(0) {
    const float* xyz = (const float*)point;
    center.x = xyz[0]; center.y = xyz[1]; center.z = xyz[2];
    radius = *(const float*)r;
}
__forceinline Math::CollisionObject::~CollisionObject() {}
__forceinline Math::AABB::AABB()
    : min(Vector4f::ZeroXYZ), max(Vector4f::ZeroXYZ), center(Vector4f::ZeroXYZ) {}
struct LocalBounds {
    int words[sizeof(Math::AABB)/sizeof(int)];
    LocalBounds() { ((Math::AABB*)words)->Math::AABB::AABB(); }
    ~LocalBounds() { ((Math::AABB*)words)->Math::AABB::~AABB(); }
};
struct __declspec(align(16)) LocalSphere {
    int words[sizeof(Math::Sphere)/sizeof(int)];
    LocalSphere() { ((Math::Sphere*)words)->Math::Sphere::Sphere(); }
    ~LocalSphere() { ((Math::Sphere*)words)->Math::Sphere::~Sphere(); }
};
static __forceinline float GetRadius(const Math::Sphere& sphere) { return sphere.radius; }
static __forceinline const float* RadiusAddress(const float& radius) { return &radius; }

namespace Math { struct Vector3f { float x,y,z; }; }
namespace Graphics { class IRenderableNode { public: virtual void f0(); virtual void f4(); virtual float* GetWorldMatrix(); }; }
namespace GraphicsStructures {
class ObjectNodeMesh : public ObjectNode {
public:
 virtual void UpdateWorldTransform(void*,void*,void*);
 virtual unsigned char GetMeshChunkFlag_0x1D0();
 virtual void GetBounds(void*,void*);
 Graphics::IRenderableNode sub180;
 char pad184[0x1c];
 Umbra::Object** field1a0;
};
}
// FUNCTION: 0x0055A450
void GraphicsStructures::ObjectNodeMesh::UpdateWorldTransform(void* a, void* b, void* c)
{
 ObjectNode::UpdateWorldTransform(a,b,c);
 if (baked) return;
 LocalSphere sphereStorage;
 Math::Sphere& sphere = *(Math::Sphere*)sphereStorage.words;
 LocalBounds box;
 __declspec(align(16)) Math::MatrixRow4f result = {0,0,0,1};
 GetBounds(&sphere,&box);
 float* matrix = sub180.GetWorldMatrix();
 __declspec(align(16)) Math::MatrixRow4f input = {sphere.center.x,sphere.center.y,sphere.center.z,1};
 __declspec(align(16)) Math::MatrixRow4f output;
 typedef float* (__cdecl *MultiplyReturningOutput)(float*,float*,float*);
 float* p = reinterpret_cast<MultiplyReturningOutput>(&Math::Matrix4x4f::MultiplyVector4)(&output.x,matrix,&input.x);
 if (&result.x != p) result = *(Math::MatrixRow4f*)p;
 struct { Math::Vector3f xyz; float padding; } projected;
 Math::Vector3f& center=projected.xyz;
 float inv = result.w != 0 ? 1.0f/result.w : 1.0f;
 Math::Sphere* oldSphere = reinterpret_cast<Math::Sphere*>(boundSphere);
 center.x=inv*result.x; center.y=(volatile float&)result.y*inv; center.z=inv*result.z;
 if (oldSphere) { oldSphere->Set((const __m128*)&center,RadiusAddress(GetRadius(sphere))); }
 else boundSphere = reinterpret_cast<Math::NodeSphere*>(new Math::Sphere(&center,RadiusAddress(GetRadius(sphere))));
 Umbra::Object* obj;
 if (field1a0 && GetMeshChunkFlag_0x1D0() && (obj = *field1a0)) {
   struct MatrixStorage { float m[16]; } mStorage, transStorage;
   Math::Matrix4x4f& m = *(Math::Matrix4x4f*)&mStorage;
   m = *(Math::Matrix4x4f*)sub180.GetWorldMatrix();
   Math::Matrix4x4f* t = m.Transpose((Math::Matrix4x4f*)&transStorage);
   struct Copy { int v[16]; };
   Copy values = *(Copy*)t;
   obj->setObjectToCellMatrix((float*)&values);
 }
}










