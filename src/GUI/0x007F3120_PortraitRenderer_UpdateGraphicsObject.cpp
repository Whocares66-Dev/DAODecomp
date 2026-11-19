// Candidate for 0x007F3120 PortraitRenderer::UpdateGraphicsObject.

namespace Renderer {
class Renderer {
public:
    void SaveQueuedScreenshots();
};
}

class PortraitRenderer {
public:
    char pad0[0x1c];
    Renderer::Renderer* unk1C;
    void UpdateGraphicsObject();
};

// FUNCTION: 0x007F3120
void PortraitRenderer::UpdateGraphicsObject()
{
    if (unk1C != 0)
        unk1C->SaveQueuedScreenshots();
}
