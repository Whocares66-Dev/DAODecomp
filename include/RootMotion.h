#pragma once
#include <xmmintrin.h>
#include <math.h>
struct Vector3 {
 float x,y,z;
 static float ToAngle(const Vector3*); static float ToAngle(const Vector3&);
 static float* FromAngle(float*,float);
 static float Elevation(const Vector3*); static float Magnitude(const Vector3&);
 static Vector3* Normalized(Vector3*, const Vector3*);
 static float AngleBetween(const Vector3*, const Vector3*);
 static Vector3* Cross(Vector3*, const Vector3*, const Vector3*);
};
namespace Math {
struct Vector4f : Vector3 {
 float w;
 Vector4f* NormalizedW(const Vector4f*);
 static float __cdecl Distance(void*,void*);
 static void* __cdecl SubHomogeneous(void*,void*,void*);
 static void* __cdecl AddHomogeneous(void*,void*,void*);
 static float* __cdecl NormalizedXYZ(float*,float*);
 __declspec(noalias) static Vector4f* __cdecl SubHomogeneous(Vector4f*,const Vector4f*,const Vector4f*);
 Vector4f() {}
 __forceinline Vector4f(const Vector4f& o) { *(__m128*)this = *(__m128*)&o; }
};
struct RollVector { float x,y,z,w; RollVector(const RollVector& o) { x=o.x; y=o.y; z=o.z; w=o.w; } ~RollVector() {} };
struct Vec3Init : Vector4f { Vec3Init() { x=0.0; y=0.0; z=0.0; } };
struct QuatInit : Vector4f { QuatInit() { x=0; y=0; z=0; w=1; } };
struct Vector3f { float x,y,z; };
}
class Quaternion { public:
 float x,y,z,w;
 Quaternion() {}
 Quaternion(float x,float y,float z,float w):x(x),y(y),z(z),w(w) {}
 __forceinline Quaternion& operator=(const Quaternion& o) { x=o.x; y=o.y; z=o.z; w=o.w; return *this; }
 static void* __cdecl Slerp(void*,void*,void*,float);
 static Quaternion* FromYawPitchRoll(Quaternion* __restrict,float,float,float);
 static float Yaw(Quaternion*);
 static float Yaw(void*);
 static float Pitch(Math::Vector4f*);
 static float Roll(Math::RollVector);
 static Math::Vector4f* FromYawPitchRoll(Math::Vector4f*,float,float,float);
 static Math::Vector4f* Multiply(Math::Vector4f*,const Math::Vector4f*,const Math::Vector4f*);
 static Quaternion* Multiply(Quaternion*,const Quaternion&,const Quaternion&);
 static Math::Vector4f* RotateVector(Math::Vector4f*,const Math::Vector4f*,const Math::Vector3f*);
 Quaternion* Conjugate(Quaternion*); float* GetYAxis(float*);
};
class AnimClip { public:
 char pad0[0x20];
 union { Vector3 endTranslation; struct { float x,y,z; }; };
 bool GetGobRotation(int,Quaternion*);
 bool GetGobTranslation(int,Vector3*);
 bool HasGobYaw(); bool HasGobAnim(); int GetLengthMs(); void GetGobRotation(int,Math::Vector4f*);
 bool GetRootTranslation(int,const Math::Vector4f*,const Quaternion*,float,Math::Vector4f*);
 bool GetRootRotation(int,const Math::Vector4f*,float,Math::Vector4f*);
 bool GetGobTranslation(int,void*);
};
class RootMotion { public:
 RootMotion(); ~RootMotion(); void Start(void*,void*,void*,float); void Init(const Math::Vector4f*,const Vector3*); void Reset(); void SetYawScale(float); void AddRotation(const Math::Vector4f*); bool Update(Math::Vector4f*,Math::Vector4f*,int); void Rebase(Math::Vector4f*,Math::Vector4f*);
 Math::Vec3Init position; Math::QuatInit baseOrientation; Math::Vector4f currentOrientation;
 float playRate; float translationScale, yawScale; int clipTimeMs; AnimClip* clip; char pad[12]; Math::Vector4f targetPosition; float targetYaw; int endTimeMs; unsigned char hasTargetPosition,hasTargetYaw,runWithoutClip; char pad2; float pauseFactor;
};




