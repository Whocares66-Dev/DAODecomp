#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include <xmmintrin.h>
#include "Math/Vector3f.h"
#include "GeodesicSphere.h"
#include "Math/Vector4f.h"
float RandomUnitFloat();
template<class V> __forceinline Math::Vector4f Scale(const V& v, float k) { Math::Vector4f r; r.x=v.x*k; r.y=v.y*k; r.z=v.z*k; return r; }
template<class V> __forceinline void ScaleInto(Math::Vector4f& r, const V& v, float k) { r.x=v.x*k; r.y=v.y*k; r.z=v.z*k; }
namespace Physics {
extern unsigned int s_randomSeed;
GeodesicSphere* GetGeodesicSphere();
Vector3f ToNxVec3(const NxVec3& v);  // 0x00837A40
// FUNCTION: 0x0081CE60
float* __stdcall GetRandomPointInShape(float* out, NxShape* shape) {
 if (!shape) { const Vector3& z=Vector3::Zero(); out[0]=z.x; out[1]=z.y; out[2]=z.z; return out; }
 if (shape->isBox()) {
  NxBoxShape* p=shape->isBox();
  Vector3f lo=ToNxVec3(p->getGlobalPosition()); Vector3f hi=ToNxVec3(p->getDimensions());
  unsigned int s1=s_randomSeed*0x343fd+0x269ec3, s2=s1*0x343fd+0x269ec3, s3=s2*0x343fd+0x269ec3; s_randomSeed=s3;
  int x=(s3>>16)&0x7fff, y=(s2>>16)&0x7fff, z=(s1>>16)&0x7fff;
  out[0]=(float)(x*6.103701889514923e-05-1.0)*hi.x+lo.x;
  out[1]=(float)(y*6.103701889514923e-05-1.0)*hi.y+lo.y;
  out[2]=(float)((float)z*6.103701889514923e-05-1.0)*hi.z+lo.z; return out;
 }
 if (shape->isCapsule()) {
  NxCapsule cap; shape->isCapsule()->getWorldCapsule(cap);
  Vector3f lo=ToNxVec3(cap.p0), hi=ToNxVec3(cap.p1);
  float a=RandomUnitFloat(); float b=RandomUnitFloat()*cap.radius; float c=1.0f-a;
  Math::Vector4f v40; ScaleInto(v40,hi,c);
  Math::Vector4f v50=Scale(lo,a);
  const Vector3* v=(const Vector3*)GetGeodesicSphere()->GetRandomVertex();
  Math::Vector4f v30=Scale(*v,b);
  *(__m128*)out=_mm_add_ps(_mm_add_ps(*(__m128*)&v50,*(__m128*)&v40),*(__m128*)&v30); return out;
 }
 if (shape->isSphere()) {
  NxSphere sphere; shape->isSphere()->getWorldSphere(sphere);
  Vector3f center=ToNxVec3(sphere.center); float radius=sphere.radius;
  float a=RandomUnitFloat(); const Vector3* v=(const Vector3*)GetGeodesicSphere()->GetRandomVertex(); float t=a*radius;
  Math::Vector4f vec; ScaleInto(vec,*v,t);
  *(__m128*)out=_mm_add_ps(*(__m128*)&center,*(__m128*)&vec); return out;
 }
 const Vector3& z=Vector3::Zero(); out[0]=z.x; out[1]=z.y; out[2]=z.z; return out;
}
}



