namespace Renderer {

class GDynamicVertexStream {
public:
    bool UploadVertexRange(int firstVertex, int count);
    void DrawLineStrip(int lineCount);
};

class ScaleformRenderer {
public:
    class FillStyle {
    public:
        void Apply(ScaleformRenderer* r);
    };

    void SetVertexShader(int index);
    void ApplyMatrix(void* matrix);

    int pad0[0x1F4 / 4];
    int pad1[(0x230 - 0x1F4) / 4];
    int unk230;
    int unk234;
    int pad2[(0x244 - 0x238) / 4];
    int unk244;
    int pad3[(0x25C - 0x248) / 4];
    int unk25C;
    int pad4[(0x268 - 0x260) / 4];
    int unk268;
    int unk26C;
    int pad5[(0x384 - 0x270) / 4];
    FillStyle fillStyle;   // 0x384

    void DrawLineStrip(int baseVertexIndex, int lineCount);
};

}

// FUNCTION: 0x00A20E80
void Renderer::ScaleformRenderer::DrawLineStrip(int baseVertexIndex, int lineCount)
{
    if (unk244 != 0) {
        unk25C = 0;
        SetVertexShader(0);
        fillStyle.Apply(this);
        ApplyMatrix((char*)this + 0x1F4);
        GDynamicVertexStream* s = (GDynamicVertexStream*)((char*)this + 0x23C);
        if (s->UploadVertexRange(baseVertexIndex, lineCount + 1)) {
            s->DrawLineStrip(lineCount);
            unk230 += lineCount;
            unk234 += 1;
            unk268 = 0;
            unk26C = 0;
        }
    }
}
