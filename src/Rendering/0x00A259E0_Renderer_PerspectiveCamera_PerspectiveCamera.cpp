// Candidate for 0x00A259E0 Renderer::PerspectiveCamera::~PerspectiveCamera. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Graphics/ICamera.h"  // verified class header (tools/adopt.py)

// The renderer header supplies its own declaration of the camera vtable.
// Give that declaration a distinct name in this translation unit.
#define ICamera ICameraRendererView
#define slot3() SetFieldOfView(float)
#define slot17() UnprojectScreenPoint(int, int, Math::Vector4f*, Math::Vector4f*)
#define slot20() GetFrustumCorners(Math::Vector4f*)
#define slot21() GetFrustumPlanes(void*)
#include "Renderer/ICameraInternal.h"  // verified class header (tools/adopt.py)
#undef slot21
#undef slot20
#undef slot17
#undef slot3
#undef ICamera

namespace Renderer {
class PerspectiveCamera : public Renderer::ICameraInternal {
public:
    virtual ~PerspectiveCamera();
    virtual void SetViewport(int x, int y, int width, int height);
    virtual void SetFieldOfView(float fieldOfView);
    virtual void UnprojectScreenPoint(int x, int y, Math::Vector4f* nearPoint, Math::Vector4f* farPoint);
    virtual void GetFrustumCorners(Math::Vector4f* outCorners);
    virtual void GetFrustumPlanes(void* planesOut);
    virtual void BuildProjection();
};
}

// FUNCTION: 0x00A259E0
Renderer::PerspectiveCamera::~PerspectiveCamera() {}
