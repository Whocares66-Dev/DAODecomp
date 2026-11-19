// Candidate for 0x004655B0 Renderer::ICameraInternal::SetViewport.

namespace Renderer {
struct Viewport {
    virtual int slot0();
    virtual void slot1(int x, int y, int width, int height, float minZ, float maxZ);
};
struct ICameraInternal {
    int pad0;
    Viewport* viewport;
    void SetViewport(int x, int y, int width, int height);
};
}

// FUNCTION: 0x004655B0
void Renderer::ICameraInternal::SetViewport(int x, int y, int width, int height)
{
    if (width < 1) {
        width = 1;
    }
    if (height < 1) {
        height = 1;
    }
    viewport->slot1(x, y, width, height, 0.0f, 1.0f);
}
