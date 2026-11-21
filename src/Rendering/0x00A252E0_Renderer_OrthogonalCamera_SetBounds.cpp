// Candidate for 0x00A252E0 Renderer::OrthogonalCamera::SetBounds. Check: python tools/daocheck.py <this file>

#include "Graphics/ICamera.h"  // verified class header (tools/adopt.py)
namespace Graphics {

}

namespace Renderer {
class ICameraInternal : public Graphics::ICamera {
public:
    virtual ~ICameraInternal();
    int pad0[(0x30 - 4) / 4];
    bool projectionDirty;
    bool pad30a;
    bool pad30b;
    bool pad30c;
    int pad34[(0x130 - 0x34) / 4];
    float nearDistance;
    float farDistance;
};

class OrthogonalCamera : public Renderer::ICameraInternal {
public:
    virtual ~OrthogonalCamera();
    void SetBounds(float left, float right, float bottom, float top, float nearDistance, float farDistance);
    int pad2[(0x140 - 0x138) / 4];
    float left;
    float right;
    float bottom;
    float top;
};
}

// FUNCTION: 0x00A252E0
void Renderer::OrthogonalCamera::SetBounds(float left, float right, float bottom, float top, float nearDistance, float farDistance) {
    projectionDirty = true;
    this->left = left;
    this->right = right;
    this->bottom = bottom;
    this->top = top;
    ICameraInternal::nearDistance = nearDistance;
    ICameraInternal::farDistance = farDistance;
}
