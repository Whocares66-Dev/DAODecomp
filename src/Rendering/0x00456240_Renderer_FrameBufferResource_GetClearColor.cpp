namespace Renderer {
struct ClearColor {
    int r;
    int g;
    int b;
    int a;
};
class FrameBufferResource {
public:
    char pad0[0x60];
    ClearColor clearColor;
    ClearColor GetClearColor() const;
};
}

// FUNCTION: 0x00456240
Renderer::ClearColor Renderer::FrameBufferResource::GetClearColor() const {
    return clearColor;
}
