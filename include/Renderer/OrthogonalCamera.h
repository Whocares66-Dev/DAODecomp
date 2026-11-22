#pragma once
#include <xmmintrin.h>
#define COPY(d, s) (*(__m128*)&(d) = *(__m128*)(s))
namespace Math {
struct __declspec(align(16)) Vector4f { float x,y,z,w; Vector4f* NormalizeW(); };
class Matrix4x4f { public:
 void ToQuaternion(void*, float);
 static float* __cdecl MultiplyVector4(float*, float*, float*);
 static void OrthoOffCenterLH(float*, float, float, float, float, float, float);
 operator float*() { return m; }
 float m[16];
};
class Plane { public: int pad[8]; void SetFromNormalDistance(const void*, float, bool); };
}
struct __declspec(align(16)) Quaternion { float x,y,z,w; static Math::Vector4f* __cdecl RotateVector(Math::Vector4f*, Quaternion*, float*); };
namespace Graphics {
class ICamera { public:
 virtual ~ICamera();
 virtual void SetPositionOrientation(float*,float*); virtual void SetViewport(int,int,int,int); virtual void SetFieldOfView(float);
 virtual void SetVec120(float*); virtual int* GetVec120(); virtual void SetNearFar(float,float); virtual void slot7();
 virtual void SetFloat13C(float); virtual void SetFloat138(float); virtual int* GetName(); virtual void GetForward(float*);
 virtual void GetUp(float*); virtual void GetRight(float*); virtual void GetPosition(float*); virtual void GetOrientation(float*);
 virtual float GetFar(); virtual void UnprojectScreenPoint(int,int,float*,float*); virtual void ProjectToScreenInt(float*,int*,int*,char*);
 virtual void ProjectToScreen(float*,float*,float*,char*); virtual void GetFrustumCorners(Math::Vector4f*); virtual void GetFrustumPlanes(void*);
 virtual void slot22(); virtual void slot23(); virtual void slot24(); virtual int GetSubmissionQueue(int); virtual void vf68();
}; }
namespace Renderer {
class Viewport { public: virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual int GetWidth(); virtual int GetHeight(); };
class ICameraInternal : public Graphics::ICamera { public:
 ICameraInternal(void*,int); virtual ~ICameraInternal();
 virtual void SetPositionOrientation(float*,float*); virtual void SetViewport(int,int,int,int); virtual void SetVec120(float*); virtual int* GetVec120();
 virtual void SetNearFar(float,float); virtual void SetFloat13C(float); virtual void SetFloat138(float); virtual int* GetName();
 virtual void GetForward(float*); virtual void GetUp(float*); virtual void GetRight(float*); virtual void GetPosition(float*); virtual void GetOrientation(float*);
 virtual float GetFar(); virtual void ProjectToScreenInt(float*,int*,int*,char*); virtual void ProjectToScreen(float*,float*,float*,char*); virtual int GetSubmissionQueue(int);
 virtual void vf6C(); virtual void vf70(); virtual void slot29(); virtual void slot30(); virtual void SetProjectionMatrix(const void*); virtual void SetViewMatrix(float*);
 virtual float GetFieldOfView(); virtual Math::Matrix4x4f GetProjectionMatrix(); virtual float* GetViewMatrix(float*); virtual void slot36(); virtual float GetNear(); virtual float GetFloat138(); virtual float GetFloat13C(); virtual void BuildProjection();
 Viewport* viewport; char pad08[0x28]; bool projectionDirty; char pad31[0xf]; float projection[16]; char pad80[0x40]; Math::Matrix4x4f cameraToWorld; char pad100[0x30]; float nearDistance,farDistance; int unk138,unk13c;
};
class OrthogonalCamera : public ICameraInternal { public:
 OrthogonalCamera(void*,int); virtual ~OrthogonalCamera(); virtual void SetFieldOfView(float); virtual void UnprojectScreenPoint(int,int,float*,float*);
 virtual void GetFrustumCorners(Math::Vector4f*); virtual void GetFrustumPlanes(void*); virtual void vf68(); virtual void vf6C(); virtual void vf70(); virtual float GetFieldOfView(); virtual void BuildProjection();
 void SetBounds(float,float,float,float,float,float); float left,right,bottom,top;
}; }

