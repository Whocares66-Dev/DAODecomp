struct Color {
    unsigned int v;
    Color() {}
    Color(unsigned int a) : v(a) {}
    Color(const Color& o) : v(o.v) {}
};

namespace GRenderer {
class Cxform {
public:
    int unk0;
    Color Transform(Color in);
};
}

namespace Renderer {

class ScaleformRenderer {
public:
    class FillStyle {
    public:
        int unk0;
        void SetColor(Color color);
    };

    int pad0[0x20C / 4];
    GRenderer::Cxform cxform;
    int pad1[(0x30C - 0x210) / 4];
    FillStyle fillStyle;

    void FillStyleColor(unsigned int argb);
};

}

// FUNCTION: 0x00A20770
void Renderer::ScaleformRenderer::FillStyleColor(unsigned int argb)
{
    fillStyle.SetColor(cxform.Transform(Color(argb)));
}
