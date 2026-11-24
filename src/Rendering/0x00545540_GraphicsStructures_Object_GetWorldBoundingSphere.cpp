#include "Math/Vector4f.h"
#include <xmmintrin.h>
#include "Graphics/IMemoryFootprint.h"
#include "Math/Matrix4x4f.h"
// Isolate the node header's unrelated dependency stand-ins.
#define Object NodeHeaderObject
#include "GraphicsStructures/ObjectNode.h"
#undef Object
namespace Math {

float __cdecl FastSqrt(float);
}
#include "GraphicsStructures/Object.h"

__forceinline float LengthSquared(Math::Matrix4x4f::Row v) { return v.y*v.y+v.x*v.x+v.z*v.z; }
__forceinline void SetPoint(Math::Vector4f& v,float a,float b,float c,float d){v.x=a;v.y=b;v.z=c;v.w=d;}
__forceinline float Midpoint(float a,float b){return a+(b/2.0);}
// FUNCTION: 0x00545540
bool GraphicsStructures::Object::GetWorldBoundingSphere(Math::Vector4f* outCenter,float* outRadius)
{
 __declspec(align(16)) Math::Vector4f diff;
 float* radius=outRadius;
 unsigned flags=GetFlags();
 if (!(flags & 0x40) && (flags & 0x30000)!=0x30000) {
  Math::Matrix4x4f::Row pos;
  *(__m128*)&diff = _mm_sub_ps(_mm_load_ps(&boundsMax.x),_mm_load_ps(&boundsMin.x));
  float len2 = LengthSquared(*(const Math::Matrix4x4f::Row*)&diff);
  if (len2 <= (double)0.0001f) return false;
  unsigned tracked=flags & 0x100;
  pos.x=0.0; pos.y=0.0; pos.z=0.0;
  if (tracked && trackedNode) trackedNode->GetWorldTranslationXYZ(&pos.x);
  else {pos.x=place.x; pos.y=place.y; pos.z=place.z;}
  Math::Matrix4x4f::Row sc;
  sc.x=scale; sc.y=scale; sc.z=scale;
  // Raw output storage avoids the header's nontrivial default constructor.
  int matrixStorage[16];
  Math::Matrix4x4f& matrix = *(Math::Matrix4x4f*)matrixStorage;
  Math::Matrix4x4f::FromQuaternionTranslationScale(&matrix,&orientation.x,&pos.x,&sc.x);
  Math::Matrix4x4f::Row mid = { Midpoint(boundsMin.x,diff.x), Midpoint(boundsMin.y,diff.y), Midpoint(boundsMin.z,diff.z), 1.0f };
  outCenter->NormalizedW(Math::Matrix4x4f::MultiplyVector4(&diff.x,matrix.m,&mid.x));
  if (tracked && trackedNode) {
   diff.x=place.x; diff.y=place.y; diff.z=place.z;
   float d2=Math::Vector4f::DistanceSquared(&diff,outCenter);
   float quarter = (float)(len2*0.25);
   if (d2 > quarter) *radius=Math::FastSqrt(d2);
   else *radius=Math::FastSqrt(len2)*0.5;
  } else *radius=Math::FastSqrt(len2)*0.5;
  if (flags & 0x10000) {
   SetPoint(boundingSphereCenter,outCenter->x,outCenter->y,outCenter->z,1.0f);
   boundingSphereRadius=*radius;
   SetFlagBits(0x20000);
  }
  return true;
 }
 diff.x=boundingSphereCenter.x; diff.y=boundingSphereCenter.y; diff.z=boundingSphereCenter.z; diff.w=boundingSphereCenter.w;
 diff.NormalizeW();
 *(__m128*)outCenter=*(__m128*)&diff;
 *radius=boundingSphereRadius;
 return true;
}
