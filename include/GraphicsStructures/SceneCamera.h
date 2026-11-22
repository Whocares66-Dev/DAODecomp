#pragma once
#include <xmmintrin.h>
#include <windows.h>
class Vector3 { public: float x,y,z; Vector3() : x(0), y(0), z(0) {} static Vector3& Zero() { static Vector3 s_vector; return s_vector; } };
namespace Math { struct Vector3 { float x,y,z; }; struct __declspec(align(16)) Vector4f { float x,y,z,w; __forceinline Vector4f(const ::Vector3& v) : x(v.x), y(v.y), z(v.z) {} }; }
namespace std { class wstring { int pad[7]; public: wstring(const wstring&); wstring(const wchar_t*); wstring& operator=(const wstring&); ~wstring(); wstring operator+(const wchar_t*) const; }; }
namespace Graphics {
class ISceneInstance;
class ICamera { public: virtual ~ICamera() {} virtual void SetPositionOrientation(float*, float*) = 0;
    virtual void SetViewport(int x, int y, int width, int height) = 0;
    virtual void SetFieldOfView(float fov) = 0;
    virtual void SetVec120(const Math::Vector4f* value) = 0;
    virtual int* GetVec120() = 0;
    virtual void SetNearFar(float nearPlane, float farPlane);
    virtual int vfunction7();
    virtual void SetFloat13C(float value) = 0;
    virtual void SetFloat138(float value) = 0;
    virtual int* GetName() = 0;
    virtual void* GetForward(void* out) = 0;
    virtual void* GetUp(void* out) = 0;
    virtual void* GetRight(void* out) = 0;
    virtual void* GetPosition(void* out) = 0;
    virtual void* GetOrientation(void* out) = 0;
    virtual float GetFar() = 0;
    virtual void UnprojectScreenPoint(int x, int y, void* outNear, void* outFar) = 0;
    virtual int ProjectToScreenInt(void* worldPoint, int* outX, int* outY, int arg4) = 0;
    virtual void ProjectToScreen(Math::Vector3* worldPoint, float* outX, float* outY, bool* outClipZNotNegative) = 0;
    virtual void GetFrustumCorners(Math::Vector4f* outCorners) = 0;
    virtual void* CreateVertexStream(int a1, int a2, int a3, int a4, int a5, int a6) = 0;
    virtual void vf58();
    virtual ISceneInstance* CreateGuiScene();
    virtual void SetScene(ISceneInstance* scene);
    virtual void* GetSubmissionQueue(int which);
    virtual void vf68();
};
class IViewportTarget { public: virtual void Slot0(); virtual void Slot1(); virtual void SetViewport(int,int,int,int); };
#ifndef DAO_USE_FULL_SCENE_INSTANCE
class ISceneInstance { public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void* GetSubmissionQueue(int);
    IViewportTarget* GetDword_0xC0(); static ISceneInstance* Create(bool); void SetCamera(void*, bool, unsigned char); static void __cdecl Destroy(ISceneInstance*);
};
#endif
}
namespace GraphicsStructures { class InnerCamera { public:
    virtual ~InnerCamera() {}
    virtual void Slot1();
    virtual void SetViewport(int, int, int, int);
    virtual void SetFieldOfView(float);
    virtual void Slot4();
    virtual void Slot5();
    virtual void SetNearFar(float, float);
    virtual void Slot7();
    virtual void Slot8(float);
    virtual void SetFloat138(float);
    virtual void Slot10();
    virtual void* GetForward(void*);
    virtual void* GetUp(void*);
    virtual void* GetRight(void*);
    virtual void* GetPosition(void*);
    virtual void* GetOrientation(void*);
    virtual float GetFar();
    virtual void ScreenPointToRay(int, int, void*, void*);
    virtual int ProjectToScreenInt(void*, int*, int*, int);
    virtual void ProjectToScreen(Math::Vector3*, float*, float*, bool*);
    virtual void GetFrustumCorners(Math::Vector4f*);
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void* GetSubmissionQueue(int);
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual float GetFloat138();
}; }
namespace GraphicsStructures {
class SceneCamera : public Graphics::ICamera {
public:
    virtual ~SceneCamera();  // slot 0, 0x00537C40
    virtual void SetPositionOrientation(float* position, float* rotation);  /* override slot 1, not yet matched, named after Renderer::ICameraInternal::SetPositionOrientation */
    virtual void SetViewport(int x, int y, int width, int height);  // override slot 2, matched, 0x00537710
    virtual void SetFieldOfView(float fov);  // override slot 3, matched, 0x00537760
    virtual void SetVec120(const Math::Vector4f* value);  // override slot 4, matched, 0x00537B80
    virtual int* GetVec120();  /* override slot 5, not yet matched, named after Renderer::ICameraInternal::GetVec120 */
    virtual void SetNearFar(float nearPlane, float farPlane);  // override slot 6, matched, 0x00537780
    virtual int vfunction7();  // override slot 7, matched, 0x00A22060
    virtual void SetFloat13C(float value);  // override slot 8, matched, 0x005377F0
    virtual void SetFloat138(float value);  // override slot 9, matched, 0x005377D0
    virtual int* GetName();  /* override slot 10, not yet matched, named after Renderer::ICameraInternal::GetName */
    virtual void* GetForward(void* out);  // override slot 11, matched, 0x00537820
    virtual void* GetUp(void* out);  // override slot 12, matched, 0x00537830
    virtual void* GetRight(void* out);  // override slot 13, matched, 0x00537840
    virtual void* GetPosition(void* out);  // override slot 14, matched, 0x005377A0
    virtual void* GetOrientation(void* out);  // override slot 15, matched, 0x005377B0
    virtual float GetFar();  // override slot 16, matched, 0x005377C0
    virtual void UnprojectScreenPoint(int x, int y, void* outNear, void* outFar);  // override slot 17, matched, 0x00537870
    virtual int ProjectToScreenInt(void* worldPoint, int* outX, int* outY, int arg4);  // override slot 18, matched, 0x00537850
    virtual void ProjectToScreen(Math::Vector3* worldPoint, float* outX, float* outY, bool* outClipZNotNegative);  // override slot 19, matched, 0x00537860
    virtual void GetFrustumCorners(Math::Vector4f* outCorners);  // override slot 20, matched, 0x00537880
    virtual void* CreateVertexStream(int a1, int a2, int a3, int a4, int a5, int a6);  // override slot 21, matched, 0x00A21F40
    virtual void vf58();  /* override slot 22, not yet matched */
    virtual Graphics::ISceneInstance* CreateGuiScene();  // override slot 23, matched, 0x005378E0
    virtual void SetScene(Graphics::ISceneInstance* scene);  // override slot 24, matched, 0x005379E0
    virtual void* GetSubmissionQueue(int which);  // override slot 25, matched, 0x00537890
    virtual void vf68();  /* override slot 26, not yet matched */
    virtual float GetFloat138();  // new slot 27, matched, 0x00537810
    SceneCamera(const std::wstring* name, bool applyAspectCorrection, int orthogonal);
    InnerCamera* innerCamera;  // +0x4 own, 2 files; also: ? SceneCamera_data (own, 10 files), ? innerCamera (own, 6 files), void* innerCamera (structs.csv, 1 files)
    std::wstring name;  // +0x8 own, 3 files
    Graphics::ICamera* sceneCamera;  // +0x24 own, 2 files; also: Renderer::OrthogonalCamera* sceneCamera (own, 1 files), ? SceneCamera_data (own, 1 files), void* sceneCamera (structs.csv, 1 files)
    Graphics::ISceneInstance* scene;  // +0x28 own, 2 files; also: void* scene (own, 1 files)
    unsigned char ownsScene;  // +0x2C own, 2 files; also: bool ownsScene (own, 1 files)
    char pad_002D[0x3];  // +0x2D unproven
    Math::Vector4f vec120;  // +0x30 own, 2 files
};
}
