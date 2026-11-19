// Candidate for 0x00A204B0 Renderer::ScaleformRenderer::FillStyleDisable. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {

class ScaleformRenderer {
public:
    class FillStyle {
    public:
        void Disable();   // 0x00A1FFC0, plain ret, no stack arguments
    };

    int pad0[0x30C / 4];  // up to the FillStyle member at +0x30C
    FillStyle fillStyle;

    void FillStyleDisable();
};

}

// FUNCTION: 0x00A204B0
void Renderer::ScaleformRenderer::FillStyleDisable()
{
    fillStyle.Disable();
}
