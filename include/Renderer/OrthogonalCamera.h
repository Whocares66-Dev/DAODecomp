#pragma once
#include "GraphicsStructures/SceneCamera.h"
#define COPY(d, s) (*(__m128*)&(d) = *(__m128*)(s))
namespace Math {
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
namespace Renderer {
class Viewport { public: virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual int GetWidth(); virtual int GetHeight(); };
class ICameraInternal : public Graphics::ICamera { public:
 ICameraInternal(void*,int); virtual ~ICameraInternal();
 virtual void SetPositionOrientation(float*,float*); virtual void SetViewport(int,int,int,int); virtual void SetVec120(const Math::Vector4f*); virtual int* GetVec120();
 virtual void SetNearFar(float,float); virtual void SetFloat13C(float); virtual void SetFloat138(float); virtual int* GetName();
 virtual void* GetForward(void*); virtual void* GetUp(void*); virtual void* GetRight(void*); virtual void* GetPosition(void*); virtual void* GetOrientation(void*);
 virtual float GetFar(); virtual int ProjectToScreenInt(void*,int*,int*,int); virtual void ProjectToScreen(Math::Vector3*,float*,float*,bool*); virtual void* GetSubmissionQueue(int);
 virtual void vf6C(); virtual void vf70(); virtual void slot29(); virtual void slot30(); virtual void SetProjectionMatrix(const void*); virtual void SetViewMatrix(float*);
 virtual float GetFieldOfView(); virtual Math::Matrix4x4f GetProjectionMatrix(); virtual float* GetViewMatrix(float*); virtual void slot36(); virtual float GetNear(); virtual float GetFloat138(); virtual float GetFloat13C(); virtual void BuildProjection();
 Viewport* viewport; char pad08[0x28]; bool projectionDirty; char pad31[0xf]; float projection[16]; char pad80[0x40]; Math::Matrix4x4f cameraToWorld; char pad100[0x30]; float nearDistance,farDistance; int unk138,unk13c;
};
class OrthogonalCamera : public ICameraInternal { public:
 OrthogonalCamera(void*,int); virtual ~OrthogonalCamera(); virtual void SetFieldOfView(float); virtual void UnprojectScreenPoint(int,int,void*,void*);
 virtual void GetFrustumCorners(Math::Vector4f*); virtual void GetFrustumPlanes(void*); virtual void vf68(); virtual void vf6C(); virtual void vf70(); virtual float GetFieldOfView(); virtual void BuildProjection();
 void SetBounds(float,float,float,float,float,float); float left,right,bottom,top;
}; }

