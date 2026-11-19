// Candidate for 0x00A25A10 Renderer::PerspectiveCamera::SetViewport.

namespace Renderer {
class ICameraInternal {
public:
    void SetViewport(int x, int y, int width, int height);
};

class PerspectiveCamera : public ICameraInternal {
public:
    int pad0[12];
    bool projectionDirty;
    unsigned char unk31;
    unsigned char unk32;
    unsigned char unk33;
    int pad1[(0x144 - 0x34) / 4];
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
