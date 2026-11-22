#ifndef WIN32
#define WIN32
#endif
#define NxMat34 NxMat34Unused
#include <NxMat34.h>
#undef NxMat34
#include <NxPhysics.h>
#include <xmmintrin.h>
struct Vec3 { float x,y,z; };
class __declspec(align(16)) Vector3 { public: float x,y,z; Vector3() : x(0),y(0),z(0) {} static float* Zero() { static Vector3 s_vector; return &s_vector.x; } };
class GeodesicSphere { public: float* GetRandomVertex(); };
float RandomUnitFloat();
__declspec(align(16)) struct Vec4 { float x,y,z,w; };
__forceinline Vec4 Scale(const Vec3& v, float k) { Vec4 r; r.x=v.x*k; r.y=v.y*k; r.z=v.z*k; return r; }
__forceinline void ScaleInto(Vec4& r, const Vec3& v, float k) { r.x=v.x*k; r.y=v.y*k; r.z=v.z*k; }
namespace Physics {
extern unsigned int s_randomSeed;
GeodesicSphere* GetGeodesicSphere();
Vector3 ToNxVec3(const Vec3&);
// FUNCTION: 0x0081CE60
float* __stdcall GetRandomPointInShape(float* out, NxShape* shape) {
 if (!shape) { float* z=Vector3::Zero(); out[0]=z[0]; out[1]=z[1]; out[2]=z[2]; return out; }
 if (shape->isBox()) {
  NxBoxShape* p=shape->isBox();
  Vector3 lo=ToNxVec3((const Vec3&)p->getGlobalPosition()); Vector3 hi=ToNxVec3((const Vec3&)p->getDimensions());
  unsigned int s1=s_randomSeed*0x343fd+0x269ec3, s2=s1*0x343fd+0x269ec3, s3=s2*0x343fd+0x269ec3; s_randomSeed=s3;
  int x=(s3>>16)&0x7fff, y=(s2>>16)&0x7fff, z=(s1>>16)&0x7fff;
  out[0]=(float)(x*6.103701889514923e-05-1.0)*hi.x+lo.x;
  out[1]=(float)(y*6.103701889514923e-05-1.0)*hi.y+lo.y;
  out[2]=(float)((float)z*6.103701889514923e-05-1.0)*hi.z+lo.z; return out;
 }
 if (shape->isCapsule()) {
  NxCapsule cap; shape->isCapsule()->getWorldCapsule(cap);
  Vector3 lo=ToNxVec3((const Vec3&)cap.p0), hi=ToNxVec3((const Vec3&)cap.p1);
  float a=RandomUnitFloat(); float b=RandomUnitFloat()*cap.radius; float c=1.0f-a;
  Vec4 v40; ScaleInto(v40,(const Vec3&)hi,c);
  Vec4 v50=Scale((const Vec3&)lo,a);
  float* v=GetGeodesicSphere()->GetRandomVertex();
  Vec4 v30=Scale(*(const Vec3*)v,b);
  *(__m128*)out=_mm_add_ps(_mm_add_ps(*(__m128*)&v50,*(__m128*)&v40),*(__m128*)&v30); return out;
 }
 if (shape->isSphere()) {
  NxSphere sphere; shape->isSphere()->getWorldSphere(sphere);
  Vector3 center=ToNxVec3((const Vec3&)sphere.center); float radius=sphere.radius;
  float a=RandomUnitFloat(); float* v=GetGeodesicSphere()->GetRandomVertex(); float t=a*radius;
  Vec4 vec; ScaleInto(vec,*(const Vec3*)v,t);
  *(__m128*)out=_mm_add_ps(*(__m128*)&center,*(__m128*)&vec); return out;
 }
 float* z=Vector3::Zero(); out[0]=z[0]; out[1]=z[1]; out[2]=z[2]; return out;
}
}



