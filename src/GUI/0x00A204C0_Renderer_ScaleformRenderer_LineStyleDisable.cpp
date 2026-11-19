// Candidate for 0x00A204C0 Renderer::ScaleformRenderer::LineStyleDisable. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {

class ScaleformRenderer {
public:
    class FillStyle {
    public:
        void Disable();
    };

    int pad0[0x384 / 4];
    FillStyle fillStyle;
    void LineStyleDisable();
};

}

// FUNCTION: 0x00A204C0
void Renderer::ScaleformRenderer::LineStyleDisable()
{
    fillStyle.Disable();
}
