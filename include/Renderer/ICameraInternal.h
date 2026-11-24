#pragma once
#include <xmmintrin.h>
#include <Renderer/SubmissionQueue.h>
#include <string>
template<> std::basic_string<wchar_t>::basic_string(const wchar_t*);
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();
namespace Renderer {
struct ICameraData { virtual ~ICameraData() {} };
struct SubmissionQueueProgram;
struct Viewport {
 virtual int slot0();
 virtual void slot1(int, int, int, int, float, float);
 virtual int slot2();
 virtual int Width(); virtual int Height();
 virtual int GetWidth(); virtual int GetHeight();
};
struct __declspec(align(16)) Matrix4x4f { __m128 r0,r1,r2,r3; };
}

namespace Math {
struct __declspec(align(16)) Vector4f { float x,y,z,w; Vector4f* NormalizeW(); };
struct __declspec(align(16)) Matrix4x4f {
 union { float m[16]; __m128 row[4]; struct { __m128 row0,row1,row2,row3; }; struct { __m128 r0,r1,r2,r3; }; };
 Matrix4x4f() {} 
 __forceinline Matrix4x4f(const Matrix4x4f& a) { row0=a.row0; row1=a.row1; row2=a.row2; row3=a.row3; }
 __forceinline Matrix4x4f& operator=(const Matrix4x4f& a) { row0=a.row0; row1=a.row1; row2=a.row2; row3=a.row3; return *this; }
 void ToQuaternion(float*, float);
 Matrix4x4f* InverseRigid(Matrix4x4f*); float* InverseRigid(float*);
 static Matrix4x4f* Multiply(Matrix4x4f*, Matrix4x4f*, Matrix4x4f*);
 static void FromQuaternion(Matrix4x4f*, float*); static void FromTranslation(Matrix4x4f*, float*);
 static Vector4f* __cdecl MultiplyVector4(float*, float*, float*);
};
struct __declspec(align(16)) Matrix4x4fBuf { float v[16]; };
}
namespace Graphics {
class ICamera {
public:
    virtual ~ICamera() {}
    virtual void SetPositionOrientation(float*, float*);
    virtual void SetViewport(int, int, int, int);
    virtual void slot3();
    virtual void SetVec120(float*);
    virtual int* GetVec120();
    virtual void SetNearFar(float, float);
    virtual float GetAspectRatio();
    virtual void SetFloat13C(float);
    virtual void SetFloat138(float);
    virtual int* GetName();
    virtual void GetForward(float*);
    virtual void GetUp(float*);
    virtual void GetRight(float*);
    virtual void GetPosition(float*);
    virtual void GetOrientation(float*);
    virtual float GetFar();
    virtual void slot17();
    virtual void ProjectToScreenInt(float*, int*, int*, char*);
    virtual void ProjectToScreen(float*, float*, float*, char*);
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual int GetSubmissionQueue(int);
    virtual void slot26();

};
}

namespace Renderer {
class ICameraInternal : public Graphics::ICamera {
public:
    virtual ~ICameraInternal();  // slot 0, 0x00465CE0
    virtual void SetPositionOrientation(float* position, float* rotation);  // override slot 1, matched, 0x00465880
    virtual void SetViewport(int x, int y, int width, int height);  // override slot 2, matched, 0x004655B0
    virtual void SetVec120(float* color);  // override slot 4, matched, 0x00465850
    virtual int* GetVec120();  // override slot 5, matched, 0x00465870
    virtual void SetNearFar(float nearValue, float farValue);  // override slot 6, matched, 0x00465670
    virtual void SetFloat13C(float value);  // override slot 8, matched, 0x004656C0
    virtual void SetFloat138(float value);  // override slot 9, matched, 0x00465690
    virtual int* GetName();  // override slot 10, matched, 0x004655A0
    virtual void GetForward(float* out);  // override slot 11, matched, 0x00465A60
    virtual void GetUp(float* out);  // override slot 12, matched, 0x00465B30
    virtual void GetRight(float* out);  // override slot 13, matched, 0x00465B70
    virtual void GetPosition(float* out);  // override slot 14, matched, 0x00465A20
    virtual void GetOrientation(float* outQuat);  // override slot 15, matched, 0x004656D0
    virtual float GetFar();  // override slot 16, matched, 0x00465760
    virtual void ProjectToScreenInt(float* world, int* x, int* y, char* inFront);  // override slot 18, matched, 0x00465700
    virtual void ProjectToScreen(float* world, float* x, float* y, char* inFront);  // override slot 19, matched, 0x00465BB0
    virtual int GetSubmissionQueue(int a0);  // override slot 25, matched, 0x004656F0
    virtual void slot27(); virtual void slot28(); virtual void slot29(); virtual void slot30();
    virtual void SetProjectionMatrix(const Matrix4x4f* matrix);  // new slot 31, matched, 0x004659E0
    virtual void SetViewMatrix(float* matrix);  // new slot 32, matched, 0x00465960
    virtual float GetFieldOfView();
    virtual Math::Matrix4x4f GetProjectionMatrix();  // new slot 34, matched, 0x00465AA0
    virtual float *GetViewMatrix(float *out);  // new slot 35, matched, 0x00465AF0
    virtual void slot36();
    virtual float GetNear();  // new slot 37, matched, 0x00465750
    virtual float GetFloat138();  // new slot 38, matched, 0x004656A0
    virtual float GetFloat13C();  // new slot 39, matched, 0x004656B0
    virtual void BuildProjection();
    void ApplyViewport();
    void LoadSubmissionProgram();
    ICameraInternal(const std::wstring& nm, int queueType);
    Viewport* viewport;
    union { int unk8; ICameraData* data; SubmissionQueueProgram* program; };
    int pad0c;
    union { float unk10[4]; struct { volatile float f10; float f14,f18; int pad1c; }; };
    float f20,f24,f28,f2c;
    union { volatile bool projectionDirty; unsigned char dirty; }; char pad31[15];
    Math::Matrix4x4f projection, view;
    Math::Matrix4x4f cameraToWorld;
    std::wstring name;
    int pad11c;
    union { __m128 vec120; int unk120; struct { float f120,f124,f128; int pad12c; }; };
    union { float nearDistance; float unk130; };
    union { float farDistance; float unk134; };
    union { float field138; float unk138; float f138; };
    union { float unk13C; float f13c; };
};
}
