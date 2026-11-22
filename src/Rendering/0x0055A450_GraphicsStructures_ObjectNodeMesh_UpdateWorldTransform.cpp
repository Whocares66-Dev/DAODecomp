#include <xmmintrin.h>
#include <new>
namespace Math {
struct Vector3f { float x,y,z; };
struct __declspec(align(16)) Vector4f { float x,y,z,w; };
class __declspec(align(16)) Sphere {
public:
 virtual ~Sphere() {}
 Sphere();
 __forceinline float GetRadius() const { return radius; }
 Sphere(const Vector3f& c, float r) { center.x=c.x; center.y=c.y; center.z=c.z; radius=r; }
 void Set(const Vector3f* c, const float& r);
 int pad4[3]; Vector3f center; float pad1c; float radius;
};
class AABB {
public:
 virtual ~AABB() {}
 int pad4[0x10c/4];
 Vector3f a; float pad11c; Vector3f b; float pad12c; Vector3f c; float pad13c;
 AABB() { a.x=0; a.y=0; a.z=0; b.x=0; b.y=0; b.z=0; c.x=0; c.y=0; c.z=0; }
};
class Matrix4x4f {
public:
 float m[16];
 Matrix4x4f& operator=(const Matrix4x4f&);
 Matrix4x4f* Transpose(Matrix4x4f*);
 static float* __cdecl MultiplyVector4(float*, float*, float*);
};
}
namespace Umbra { class Object { public: void setObjectToCellMatrix(const float*); }; }
namespace Graphics { class IRenderableNode { public: virtual void f0(); virtual void f4(); virtual float* GetWorldMatrix(); }; }
namespace GraphicsStructures {
class ObjectNode {
public:
 virtual ~ObjectNode() {}
 virtual void f01(); virtual void f02(); virtual void f03(); virtual void f04(); virtual void f05(); virtual void f06(); virtual void f07(); virtual void f08(); virtual void f09(); virtual void f0a(); virtual void f0b(); virtual void f0c(); virtual void f0d(); virtual void f0e(); virtual void f0f(); virtual void f10();
 virtual void UpdateWorldTransform(void*,void*,void*);
 virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19(); virtual void f1a(); virtual void f1b(); virtual void f1c(); virtual void f1d(); virtual void f1e(); virtual void f1f(); virtual void f20();
 virtual unsigned char GetMeshChunkFlag_0x1D0(); virtual void GetBounds(void*,void*);
 char pad4[0x160]; Math::Sphere* boundSphere; char pad168[0x11]; unsigned char flag179; char pad17a[6]; Graphics::IRenderableNode sub180; char pad184[0x1c]; Umbra::Object** field1a0;
};
class ObjectNodeMesh : public ObjectNode { public: void UpdateWorldTransform(void*,void*,void*); };
}
// FUNCTION: 0x0055A450
void GraphicsStructures::ObjectNodeMesh::UpdateWorldTransform(void* a, void* b, void* c)
{
 ObjectNode::UpdateWorldTransform(a,b,c);
 if (flag179) return;
 Math::Sphere sphere;
 Math::AABB box;
 Math::Vector4f result = {0,0,0,1};
 GetBounds(&sphere,&box);
 float* matrix = sub180.GetWorldMatrix();
 Math::Vector4f input = {sphere.center.x,sphere.center.y,sphere.center.z,1};
 Math::Vector4f output;
 float* p = Math::Matrix4x4f::MultiplyVector4(&output.x,matrix,&input.x);
 if (&result.x != p) result = *(Math::Vector4f*)p;
 struct { Math::Vector3f xyz; float padding; } projected;
 Math::Vector3f& center=projected.xyz;
 float inv = result.w != 0 ? 1.0f/result.w : 1.0f;
 Math::Sphere* oldSphere = boundSphere;
 center.x=inv*result.x; center.y=(volatile float&)result.y*inv; center.z=inv*result.z;
 if (oldSphere) { oldSphere->Set(&center,sphere.GetRadius()); }
 else boundSphere = new Math::Sphere(center,sphere.GetRadius());
 Umbra::Object* obj;
 if (field1a0 && GetMeshChunkFlag_0x1D0() && (obj = *field1a0)) {
   Math::Matrix4x4f m, trans;
   m = *(Math::Matrix4x4f*)sub180.GetWorldMatrix();
   Math::Matrix4x4f* t = m.Transpose(&trans);
   struct Copy { int v[16]; };
   Copy values = *(Copy*)t;
   obj->setObjectToCellMatrix((float*)&values);
 }
}






