namespace Renderer {

class ScaleformRenderer {
public:
    class FillStyle {
    public:
        void SetBitmap(const void* fill, void* target);
    };

    int pad0[0x20C / 4];
    int unk20C[(0x30C - 0x20C) / 4];
    FillStyle fillStyle;

    void FillStyleBitmap(const void* fill);
};

}

// FUNCTION: 0x00A20D20
void Renderer::ScaleformRenderer::FillStyleBitmap(const void* fill)
{
    fillStyle.SetBitmap(fill, unk20C);
}
