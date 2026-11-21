// Candidate for 0x00A25290 Renderer::OrthogonalCamera::BuildProjection. Check: python tools/daocheck.py <this file>

#include "Graphics/ICamera.h"  // verified class header (tools/adopt.py)
namespace Math {
class Matrix4x4f {
public:
    static void OrthoOffCenterLH(float* out, float left, float right, float bottom, float top, float nearDistance, float farDistance);
};
}

namespace Graphics {

}

namespace Renderer {
class ICameraInternal : public Graphics::ICamera {
public:
    virtual ~ICameraInternal();
    int pad0[(0x40 - 4) / 4];
    float projection[16];
    int pad80[(0x130 - 0x80) / 4];
    float nearDistance;
    float farDistance;
};

class OrthogonalCamera : public Renderer::ICameraInternal {
public:
    virtual ~OrthogonalCamera();
    void BuildProjection();
    int pad2[(0x140 - 0x138) / 4];
    float left;
    float right;
    float bottom;
    float top;
};
}

// FUNCTION: 0x00A25290
void Renderer::OrthogonalCamera::BuildProjection() {
    Math::Matrix4x4f::OrthoOffCenterLH(projection, left, right, bottom, top, nearDistance, farDistance);
}
