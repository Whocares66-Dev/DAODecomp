namespace Renderer {

class ScaleformRenderer {
public:
    class FillStyle {
    public:
        void SetGouraud(int gfillType, void* tex0, void* tex1, void* tex2, void* data);
    };

    int pad0[0x20C / 4];
    int field20C[(0x30C - 0x20C) / 4];
    FillStyle fillStyle;

    void FillStyleGouraud(int gfillType, void* tex0, void* tex1, void* tex2);
};

}

// FUNCTION: 0x00A20D40
void Renderer::ScaleformRenderer::FillStyleGouraud(int gfillType, void* tex0, void* tex1, void* tex2)
{
    fillStyle.SetGouraud(gfillType, tex0, tex1, tex2, field20C);
}
