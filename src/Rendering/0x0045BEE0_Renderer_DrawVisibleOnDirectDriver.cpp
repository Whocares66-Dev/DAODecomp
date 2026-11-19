// Candidate for 0x0045BEE0 Renderer::DrawVisibleOnDirectDriver.

extern bool g_finalScenePass;

namespace Graphics {
void __cdecl SelectRenderThreadDriver(bool threaded);
}

namespace Renderer {

class Renderer {
public:
    void DrawVisible();
    void DrawVisibleOnDirectDriver();
};

}

// FUNCTION: 0x0045BEE0
void Renderer::Renderer::DrawVisibleOnDirectDriver()
{
    if (g_finalScenePass) {
        Graphics::SelectRenderThreadDriver(true);
    }
    DrawVisible();
}
