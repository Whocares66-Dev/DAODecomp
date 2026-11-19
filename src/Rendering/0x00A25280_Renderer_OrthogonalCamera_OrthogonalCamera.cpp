// Candidate for 0x00A25280 Renderer::OrthogonalCamera::~OrthogonalCamera. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {
class ICamera {
public:
    virtual ~ICamera();
};
}

namespace Renderer {
class ICameraInternal : public Graphics::ICamera {
public:
    virtual ~ICameraInternal();
};

class OrthogonalCamera : public Renderer::ICameraInternal {
public:
    virtual ~OrthogonalCamera();
};
}

// FUNCTION: 0x00A25280
Renderer::OrthogonalCamera::~OrthogonalCamera() {
}
