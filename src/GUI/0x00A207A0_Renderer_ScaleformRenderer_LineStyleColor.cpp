namespace Renderer {

struct Color {
    unsigned int v;
    Color() {}
    Color(unsigned int x) : v(x) {}
    Color(const Color& o) : v(o.v) {}
};

namespace GRenderer {
class Cxform {
public:
    Color Transform(Color color);
};
}

class ScaleformRenderer {
public:
    class FillStyle {
    public:
        void SetColor(Color argb);
    };

    int pad0[0x20C / 4];
    GRenderer::Cxform cxform;
    int pad1[(0x384 - 0x210) / 4];
    FillStyle fillStyle;

    void LineStyleColor(unsigned int argb);
};

}

// FUNCTION: 0x00A207A0
void Renderer::ScaleformRenderer::LineStyleColor(unsigned int argb)
{
    Color c(argb);
    fillStyle.SetColor(cxform.Transform(c));
}
