#pragma once
#include "Math/Plane.h"
#include "Renderer/ICameraInternal.h"
#include "Quaternion.h"
#define COPY(d, s) (*(__m128 *)&(d) = *(__m128 *)(s))
namespace Renderer {
class OrthogonalCamera : public ICameraInternal {
public:
  OrthogonalCamera(const ECBase::ECString &, int);
  virtual ~OrthogonalCamera();
  virtual void SetFieldOfView(float);
  virtual void UnprojectScreenPoint(int, int, Math::Vector4f *,
                                    Math::Vector4f *);
  virtual void GetFrustumCorners(Math::Vector4f *);
  virtual void GetFrustumPlanes(void *);
  virtual float GetFieldOfView();
  virtual void BuildProjection();
  void SetBounds(float, float, float, float, float, float);
  float left, right, bottom, top;
};
} // namespace Renderer
