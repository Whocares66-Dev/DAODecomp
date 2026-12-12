#pragma once
#include "Math/Plane.h"
#include "Renderer/ICameraInternal.h"
#include "Quaternion.h"
namespace Renderer
{
class OrthogonalCamera : public ICameraInternal
{
  public:
    OrthogonalCamera(const ECBase::ECString &, int);
    virtual ~OrthogonalCamera();
    virtual int GetCameraType() // slot 26: returns 1
    {
        return 1;
    }
    virtual bool IsOrthogonal() // Stub::ReturnTrue 0x004137C0
    {
        return true;
    }
    virtual OrthogonalCamera *AsOrthogonalCamera() // Stub::ReturnThis 0x0079AF30
    {
        return this;
    }
    virtual void SetFieldOfView(float);
    virtual void UnprojectScreenPoint(int, int, Math::Vector4f *, Math::Vector4f *);
    virtual void GetFrustumCorners(Vector3f *); // slot 20, folded with Stub::NoOp_4 (0x00455850)
    virtual void GetFrustumPlanes(Math::Plane *);
    virtual float GetFieldOfView();
    virtual void BuildProjection();
    void SetBounds(float, float, float, float, float, float);
    float left, right, bottom, top;
};
} // namespace Renderer
