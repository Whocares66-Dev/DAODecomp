#pragma once
namespace Math
{
class Plane;
}

class Quaternion;
struct Vector3f;

namespace ECBase
{
class ECString;
}
namespace Math
{
class Vector4f;
}
namespace Renderer
{
class SubmissionQueue;
}
namespace Graphics
{
class ISceneInstance;
// The getters at 11-15 return their out parameter (eax still holds it at
// ICameraInternal's returns; SceneCamera tail-jumps through them). vftable
// 0x00AE7C1C: 27 slots, ICamera's own function at 0 (0x004657A0) and the stubs
// at 6, 7, 22-26. Slots 1-5, 8-21 are pure virtual in the exe;
// Renderer::ICameraInternal (0x00AE7C8C) overrides all but 3, 17, 20 and 21
// (PerspectiveCamera does).
class ICamera
{
  public:
    virtual ~ICamera()
    {
    }
    virtual void SetPositionOrientation(const float *position, const float *rotation) = 0;
    virtual void SetViewport(int x, int y, int width, int height) = 0;
    virtual void SetFieldOfView(float fov) = 0;
    virtual void SetVec120(float *value) = 0;
    virtual float *GetVec120() = 0;
    virtual void SetNearFar(float nearPlane,
                            float farPlane); // 0x00738C90, an empty body
    virtual float GetAspectRatio();          // 0x0096BDE0: fld1; ret
    virtual void SetFloat13C(float value) = 0;
    virtual void SetFloat138(float value) = 0;
    virtual const ECBase::ECString *GetName() = 0;
    virtual float *GetForward(float *out) = 0;
    virtual float *GetUp(float *out) = 0;
    virtual float *GetRight(float *out) = 0;
    virtual float *GetPosition(float *out) = 0;
    virtual Quaternion *GetOrientation(Quaternion *outQuat) = 0;
    virtual float GetFar() = 0;
    virtual void UnprojectScreenPoint(int x, int y, Math::Vector4f *nearPoint, Math::Vector4f *farPoint) = 0;
    virtual void ProjectToScreenInt(const Math::Vector4f &world, long *x, long *y, char *inFront) = 0;
    virtual void ProjectToScreen(const Math::Vector4f &world, float *x, float *y, char *inFront) = 0;
    // CCObject::GetOffscreenIndicatorPosition constructs eight Vector3f elements before calling slot 20 (0x0069621E).
    virtual void GetFrustumCorners(Vector3f *outCorners) = 0;
    virtual void GetFrustumPlanes(Math::Plane *planesOut) = 0;
    virtual ISceneInstance *GetScene();                               // 0x004137B0: returns 0
    virtual ISceneInstance *CreateGuiScene();                         // 0x004137B0
    virtual void SetScene(ISceneInstance *scene);                     // 0x00455850, an empty body
    virtual Renderer::SubmissionQueue *GetSubmissionQueue(int which); // 0x009BD510: returns 0
    virtual int GetCameraType();                                      // 0x004CE240: returns 3
};
} // namespace Graphics
