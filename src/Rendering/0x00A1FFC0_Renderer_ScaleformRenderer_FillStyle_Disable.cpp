// Candidate for 0x00A1FFC0 Renderer::ScaleformRenderer::FillStyle::Disable. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {
class ScaleformRenderer {
public:
    class FillStyle {
    public:
        int unk0;
        int pad4[11];
        int unk30;
        void Disable();
    };
};
}

// FUNCTION: 0x00A1FFC0
void Renderer::ScaleformRenderer::FillStyle::Disable()
{
    unk0 = 0;
    unk30 = 0;
}
