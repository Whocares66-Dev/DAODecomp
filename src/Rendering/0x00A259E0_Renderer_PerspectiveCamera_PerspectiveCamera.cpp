// Candidate for 0x00A259E0 Renderer::PerspectiveCamera::~PerspectiveCamera. Check: python tools/daocheck.py <this file>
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
}

namespace Renderer {
class PerspectiveCamera : public Renderer::ICameraInternal {
public:
    virtual ~PerspectiveCamera();
};
}

// FUNCTION: 0x00A259E0
Renderer::PerspectiveCamera::~PerspectiveCamera() {}
