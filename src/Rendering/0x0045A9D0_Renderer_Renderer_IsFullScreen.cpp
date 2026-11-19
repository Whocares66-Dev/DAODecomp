// Candidate for 0x0045A9D0 Renderer::Renderer::IsFullScreen.

namespace Graphics {
struct DisplaySettings {
    int unk0;
    int unk4;
    bool fullScreen;
};

class GraphicsDriver {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual DisplaySettings* GetDisplaySettings(void* out);
};
}

namespace Renderer {
class Renderer {
public:
    int pad0[2];
    Graphics::GraphicsDriver* device;
    bool IsFullScreen();
};
}

// FUNCTION: 0x0045A9D0
bool Renderer::Renderer::IsFullScreen()
{
    Graphics::DisplaySettings* s;
    int buf[3];
    s = device->GetDisplaySettings(buf);
    return s->fullScreen == false;
}
