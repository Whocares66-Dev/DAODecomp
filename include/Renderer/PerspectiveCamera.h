#pragma once
// Renderer::PerspectiveCamera: ICameraInternal with a perspective projection.
// 0x150 bytes (structs.csv), vftable 0x00B2xxxx: ICameraInternal's slots with
// 3, 7, 17, 20, 21, 33 and 40 overridden, SetProjectionParameters new at 41.
#include <stddef.h>
#include "Renderer/ICameraInternal.h"
namespace Math { class Plane; }

namespace Renderer
{
class PerspectiveCamera : public ICameraInternal
{
  public:
    PerspectiveCamera(const ECBase::ECString &name, bool applyAspectCorrection,
                      int queueType); // 0x00A25B30
    virtual ~PerspectiveCamera();     // slot 0, 0x00A25BE0 (body 0x00A259E0)
    virtual int vf68()                // slot 26: returns 0
    {
        return 0;
    }
    virtual bool IsPerspective() // Stub::ReturnTrue 0x004137C0
    {
        return true;
    }
    virtual PerspectiveCamera *AsPerspectiveCamera() // Stub::ReturnThis 0x0079AF30
    {
        return this;
    }
    virtual void SetViewport(int x, int y, int width,
                             int height);           // slot 2, 0x00A25A10
    virtual void SetFieldOfView(float fieldOfView); // slot 3, 0x00A25A50
    virtual float GetAspectRatio();                 // slot 7, 0x00A25A00
    virtual void UnprojectScreenPoint(int x, int y, Math::Vector4f *nearPoint,
                                      Math::Vector4f *farPoint); // slot 17, 0x00A262D0
    virtual void GetFrustumCorners(Math::Vector4f *outCorners);  // slot 20
    virtual void GetFrustumPlanes(Math::Plane *planesOut);              // slot 21, 0x00A25FF0
    virtual float GetFieldOfView();                              // slot 33, 0x00A259F0
    virtual void BuildProjection();                              // slot 40, 0x00A25AD0
    virtual void SetProjectionParameters(float fieldOfView, float aspect, float nearDistance,
                                         float farDistance); // slot 41, 0x00A25A70
    float GetAspectCorrection();                             // 0x00A25AA0

    float fieldOfView;             // +0x140
    float aspectRatio;             // +0x144
    unsigned char useDriverAspect; // +0x148
    char pad_0149[0x7];            // +0x149
};
typedef char PerspectiveCamera_off_fieldOfView[offsetof(PerspectiveCamera, fieldOfView) == 0x140 ? 1 : -1];
typedef char PerspectiveCamera_off_aspectRatio[offsetof(PerspectiveCamera, aspectRatio) == 0x144 ? 1 : -1];
typedef char PerspectiveCamera_off_useDriverAspect[offsetof(PerspectiveCamera, useDriverAspect) == 0x148 ? 1 : -1];
typedef char PerspectiveCamera_size[sizeof(PerspectiveCamera) == 0x150 ? 1 : -1];
} // namespace Renderer
