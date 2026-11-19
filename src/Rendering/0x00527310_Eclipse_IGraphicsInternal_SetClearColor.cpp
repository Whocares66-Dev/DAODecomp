// Candidate for 0x00527310 Eclipse::IGraphicsInternal::SetClearColor.

namespace Renderer {
class Renderer {
public:
    void SetClearColor(float* rgba);
};
}

namespace Eclipse {
class IGraphicsInternal {
public:
    char pad0[0x58];
    Renderer::Renderer* renderer;

    virtual void SetClearColor(float* rgba);
};
}

// FUNCTION: 0x00527310
void Eclipse::IGraphicsInternal::SetClearColor(float* rgba)
{
    if (renderer != 0)
        renderer->SetClearColor(rgba);
}
