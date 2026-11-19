// Candidate for 0x00A25240 Renderer::OrthogonalCamera::OrthogonalCamera. Check: python tools/daocheck.py <this file>

namespace Graphics {
class ICamera {
public:
    virtual ~ICamera();
};
}

namespace Renderer {
class ICameraInternal : public Graphics::ICamera {
public:
    ICameraInternal(void* name, int queueType);
    virtual ~ICameraInternal();
    int pad0[(0x140 - 4) / 4];
};

class OrthogonalCamera : public Renderer::ICameraInternal {
public:
    OrthogonalCamera(void* name, int queueType);
    virtual ~OrthogonalCamera();
    float left;
    float right;
    float bottom;
    float top;
};
}

// FUNCTION: 0x00A25240
Renderer::OrthogonalCamera::OrthogonalCamera(void* name, int queueType)
    : ICameraInternal(name, queueType) {
    left = 0.0f;
    right = 0.0f;
    bottom = 0.0f;
    top = 0.0f;
}
