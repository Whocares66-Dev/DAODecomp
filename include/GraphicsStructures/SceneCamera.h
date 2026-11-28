#pragma once
#include "Math/Vector4f.h"
#include "Math/Vector3.h"
#include "Math/Vector3f.h"
#include <xmmintrin.h>
#include <windows.h>
#include "ECBase/ECString.h"
#include "Graphics/ICamera.h"
#include "Graphics/ISceneInstance.h"
#include "Renderer/ICameraInternal.h"
namespace GraphicsStructures
{
class SceneCamera : public Graphics::ICamera
{
  public:
    virtual ~SceneCamera(); // slot 0, 0x00537C40
    virtual void SetPositionOrientation(float *position,
                                        float *rotation); /* override slot 1, not yet matched, named after
                                                             Renderer::ICameraInternal::SetPositionOrientation */
    virtual void SetViewport(int x, int y, int width,
                             int height);   // override slot 2, matched, 0x00537710
    virtual void SetFieldOfView(float fov); // override slot 3, matched, 0x00537760
    virtual void SetVec120(float *value);   // override slot 4, matched, 0x00537B80
    virtual int *GetVec120();               /* override slot 5, not yet matched, named after
                                               Renderer::ICameraInternal::GetVec120 */
    virtual void SetNearFar(float nearPlane,
                            float farPlane);  // override slot 6, matched, 0x00537780
    virtual float GetAspectRatio();           // override slot 7, matched, 0x00A22060
    virtual void SetFloat13C(float value);    // override slot 8, matched, 0x005377F0
    virtual void SetFloat138(float value);    // override slot 9, matched, 0x005377D0
    virtual int *GetName();                   /* override slot 10, not yet matched, named after
                                                 Renderer::ICameraInternal::GetName */
    virtual void *GetForward(float *out);     // override slot 11, matched, 0x00537820
    virtual void *GetUp(float *out);          // override slot 12, matched, 0x00537830
    virtual void *GetRight(float *out);       // override slot 13, matched, 0x00537840
    virtual void *GetPosition(float *out);    // override slot 14, matched, 0x005377A0
    virtual void *GetOrientation(float *out); // override slot 15, matched, 0x005377B0
    virtual float GetFar();                   // override slot 16, matched, 0x005377C0
    virtual void UnprojectScreenPoint(int x, int y, Math::Vector4f *outNear,
                                      Math::Vector4f *outFar); // override slot 17, matched, 0x00537870
    virtual void ProjectToScreenInt(float *worldPoint, int *outX, int *outY,
                                    char *arg4); // override slot 18, matched, 0x00537850
    virtual void ProjectToScreen(float *worldPoint, float *outX, float *outY,
                                 char *outClipZNotNegative);          // override slot 19, matched, 0x00537860
    virtual void GetFrustumCorners(Math::Vector4f *outCorners);       // override slot 20, matched, 0x00537880
    virtual void GetFrustumPlanes(void *planesOut);                   // override slot 21, matched, 0x00A21F40
    virtual void vf58();                                              /* override slot 22, not yet matched */
    virtual Graphics::ISceneInstance *CreateGuiScene();               // override slot 23, matched, 0x005378E0
    virtual void SetScene(Graphics::ISceneInstance *scene);           // override slot 24, matched, 0x005379E0
    virtual Renderer::SubmissionQueue *GetSubmissionQueue(int which); // override slot 25, matched, 0x00537890
    virtual int vf68();                                               /* override slot 26, not yet matched */
    virtual float GetFloat138();                                      // new slot 27, matched, 0x00537810
    SceneCamera(const ECBase::ECString *name, bool applyAspectCorrection, int orthogonal);
    Renderer::ICameraInternal *innerCamera; // +0x4 own, 2 files; also: ? SceneCamera_data (own, 10
                                            // files), ? innerCamera (own, 6 files), void* innerCamera
                                            // (structs.csv, 1 files)
    ECBase::ECString name;                  // +0x8 own, 3 files
    Graphics::ICamera *sceneCamera;         // +0x24 own, 2 files; also: Renderer::OrthogonalCamera*
                                            // sceneCamera (own, 1 files), ? SceneCamera_data (own, 1
                                            // files), void* sceneCamera (structs.csv, 1 files)
    Graphics::ISceneInstance *scene;        // +0x28 own, 2 files; also: void* scene (own, 1 files)
    unsigned char ownsScene;                // +0x2C own, 2 files; also: bool ownsScene (own, 1 files)
    char pad_002D[0x3];                     // +0x2D unproven
    Vector3f vec120;                        // +0x30: built from Vector3::Zero() x,y,z only (0x00537A00),
                                            // stored whole by SetVec120 0x00537B80
};
} // namespace GraphicsStructures
