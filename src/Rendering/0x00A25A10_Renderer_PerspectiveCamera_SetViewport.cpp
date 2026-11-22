// Candidate for 0x00A25A10 Renderer::PerspectiveCamera::SetViewport.

#include "Renderer/ICameraInternal.h"  // verified class header (tools/adopt.py)
namespace Renderer {
class PerspectiveCamera : public ICameraInternal {
public:
    float fieldOfView;
    float aspectRatio;
    void SetViewport(int x, int y, int width, int height);
};
}

// FUNCTION: 0x00A25A10
void Renderer::PerspectiveCamera::SetViewport(int x, int y, int width, int height)
{
    if (width != 0 && height != 0) {
        ICameraInternal::SetViewport(x, y, width, height);
        this->projectionDirty = true;
        this->aspectRatio = (float)width / (float)height;
    }
}
