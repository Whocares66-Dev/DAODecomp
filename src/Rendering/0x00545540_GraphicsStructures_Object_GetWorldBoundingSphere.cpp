#include <xmmintrin.h>
#include "Graphics/IMemoryFootprint.h"
#define Vector4f MatrixHeaderVector4f
#include "Math/Matrix4x4f.h"
#undef Vector4f
// Isolate the node header's unrelated dependency stand-ins.
#define Vector4f NodeHeaderVector4f
#define Matrix4x4f NodeHeaderMatrix4x4f
#define Object NodeHeaderObject
#define IMemoryFootprint NodeHeaderMemoryFootprint
#include "GraphicsStructures/ObjectNode.h"
#undef IMemoryFootprint
#undef Object
#undef Matrix4x4f
#undef Vector4f
namespace Math {
struct Vector4f {
 float x,y,z,w;
 Vector4f() {}
 __forceinline Vector4f(float a,float b,float c,float d):x(a),y(b),z(c),w(d) {}
 __forceinline void Set(float a,float b,float c,float d){x=a;y=b;z=c;w=d;}
 void* NormalizedW(float* source);
 Vector4f* NormalizeW();
 static float DistanceSquared(const Vector4f*,const Vector4f*);
};
float __cdecl FastSqrt(float);
}
namespace Graphics {
class IBaseObject : public IMemoryFootprint {
public:
 virtual void GetMemoryFootprint(int*,int*);
 virtual void vf08(); virtual void GetModelName(); virtual void SetPlace(); virtual void SetPlaceXYZ();
 virtual void SetPlaceTeleport(); virtual void SetOrientation(); virtual void SetTextureVariant(); virtual void GetTexturedMeshNames();
 virtual void SetLightmapOnMeshNodes(); virtual void ApplyLightmapRecords(); virtual void vfunction12(); virtual void GetPlace(); virtual void GetOrientation();
 virtual void vf3C(); virtual void vf40(); virtual void IsInScene(); virtual void AsAnimatable(); virtual void vf4C(); virtual void AsSimulatable(); virtual void vf54();
 virtual void AsRenderable(); virtual void vf5C(); virtual void AsFaceAnimatable(); virtual void GetSingleMeshInterface(); virtual void GetNodesOfKind(); virtual void GetCrustMap();
 virtual void FindRenderableNodeByName(); virtual void HasNodeOfKind(); virtual void FindCrustHookNodeByName(); virtual void FindCrustHookNode(); virtual void vf80(); virtual void vf84();
 virtual void HasTriggerSubObject(); virtual void SetKinematic(); virtual void SetDynamic(); virtual void SetRoom(); virtual void SetRoomId();
 virtual void SetFlagBits(unsigned); virtual void ClearFlagBits(unsigned); virtual unsigned GetFlags();
};
}
namespace GraphicsStructures {
class Object {
public:
 virtual void vf00();
 Graphics::IBaseObject base;
 int pad1[0x50/4]; float scale;
 int pad2[0x88/4]; ObjectNode* trackedNode; int pad3[5];
 Math::Vector4f place, lastPlace, orientation; int pad4[4];
 Math::Vector4f boundsMin, boundsMax; int pad5[0x150/4];
 Math::Vector4f boundingSphereCenter; float boundingSphereRadius;
 bool GetWorldBoundingSphere(Math::Vector4f* outCenter,float* outRadius);
};
}
__forceinline float LengthSquared(Math::Vector4f v) { return v.y*v.y+v.x*v.x+v.z*v.z; }
__forceinline float Midpoint(float a,float b){return a+(b/2.0);}
// FUNCTION: 0x00545540
bool GraphicsStructures::Object::GetWorldBoundingSphere(Math::Vector4f* outCenter,float* outRadius)
{
 __declspec(align(16)) Math::Vector4f diff;
 float* radius=outRadius;
 unsigned flags=base.GetFlags();
 if (!(flags & 0x40) && (flags & 0x30000)!=0x30000) {
  Math::Vector4f pos;
  *(__m128*)&diff = _mm_sub_ps(_mm_load_ps(&boundsMax.x),_mm_load_ps(&boundsMin.x));
  float len2 = LengthSquared(diff);
  if (len2 <= (double)0.0001f) return false;
  unsigned tracked=flags & 0x100;
  pos.x=0.0; pos.y=0.0; pos.z=0.0;
  if (tracked && trackedNode) trackedNode->GetWorldTranslationXYZ(&pos.x);
  else {pos.x=place.x; pos.y=place.y; pos.z=place.z;}
  Math::Vector4f sc;
  sc.x=scale; sc.y=scale; sc.z=scale;
  // Raw output storage avoids the header's nontrivial default constructor.
  int matrixStorage[16];
  Math::Matrix4x4f& matrix = *(Math::Matrix4x4f*)matrixStorage;
  Math::Matrix4x4f::FromQuaternionTranslationScale(&matrix,&orientation.x,&pos.x,&sc.x);
  Math::Vector4f mid(Midpoint(boundsMin.x,diff.x), Midpoint(boundsMin.y,diff.y), Midpoint(boundsMin.z,diff.z), 1.0f);
  // The original x86 caller consumes the output pointer left in EAX.
  typedef float* (__cdecl *MultiplyReturningOutput)(float*,float*,float*);
  outCenter->NormalizedW(reinterpret_cast<MultiplyReturningOutput>(
      &Math::Matrix4x4f::MultiplyVector4)(&diff.x,matrix.m,&mid.x));
  if (tracked && trackedNode) {
   diff.x=place.x; diff.y=place.y; diff.z=place.z;
   float d2=Math::Vector4f::DistanceSquared(&diff,outCenter);
   float quarter = (float)(len2*0.25);
   if (d2 > quarter) *radius=Math::FastSqrt(d2);
   else *radius=Math::FastSqrt(len2)*0.5;
  } else *radius=Math::FastSqrt(len2)*0.5;
  if (flags & 0x10000) {
   boundingSphereCenter.Set(outCenter->x,outCenter->y,outCenter->z,1.0f);
   boundingSphereRadius=*radius;
   base.SetFlagBits(0x20000);
  }
  return true;
 }
 diff.x=boundingSphereCenter.x; diff.y=boundingSphereCenter.y; diff.z=boundingSphereCenter.z; diff.w=boundingSphereCenter.w;
 diff.NormalizeW();
 *(__m128*)outCenter=*(__m128*)&diff;
 *radius=boundingSphereRadius;
 return true;
}
