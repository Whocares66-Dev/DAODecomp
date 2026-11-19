// Candidate for 0x00A20630 Renderer::ScaleformRenderer::FillStyle::SetColor. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {
class ScaleformRenderer {
public:
    class FillStyle {
    public:
        int unk0;
        int unk4;
        unsigned int color;
        void SetColor(unsigned int color);
    };
};
}

// FUNCTION: 0x00A20630
void Renderer::ScaleformRenderer::FillStyle::SetColor(unsigned int color)
{
    unk0 = 1;
    this->color = color;
}
