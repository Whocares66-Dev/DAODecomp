struct Color {
    unsigned int value;
    Color(unsigned int v) : value(v) {}
    Color(const Color& o) : value(o.value) {}
};

namespace Renderer {
class ScaleformRenderer {
public:
    class FillStyle {
    public:
        int unk0;
        int unk4;
        unsigned int color;
        float cx[8];
        int unk2C;
        int unk30;
        int pad34[7];
        int unk50;
        void Apply(void* renderer);
    };
    int pad0[14];
    void* unk38;
    int pad3C[0xAF];
    int unk2F8;

    void SetPixelShader(int index);
    void ApplyBlendMode(int mode);
    void ApplySampleMode(int stage, int mode);
    void ApplyFillTexture(void* fill, int x);
    void ApplyCxform(const float* cxform);
    void ApplyColor(Color color);
};
}

// FUNCTION: 0x00A20B30
void Renderer::ScaleformRenderer::FillStyle::Apply(void* renderer)
{
    ScaleformRenderer* r = (ScaleformRenderer*)renderer;
    typedef void (__thiscall *VFn)(void*, int, int);
    r->ApplyBlendMode(r->unk2F8);
    int uVar1;
    if (*((unsigned char*)this + 0xb) == 0xff && r->unk2F8 <= 1 && unk0 != 3) {
        uVar1 = 0;
    } else {
        uVar1 = 1;
    }
    ((VFn)(*(void***)r->unk38)[39])(r->unk38, 0xb, uVar1);

    if (unk0 == 1) {
        r->SetPixelShader(1);
        r->ApplyColor(color);
        return;
    }
    if (unk0 == 2) {
        r->ApplyColor(color);
        r->ApplySampleMode(0, unk50);
        void* fill = &unk30;
        if (unk30 == 0) {
            r->SetPixelShader(0);
            return;
        }
        ((VFn)(*(void***)r->unk38)[39])(r->unk38, 0xb, 1);
        if (r->unk2F8 == 3 || r->unk2F8 == 6) {
            r->SetPixelShader(3);
        } else {
            r->SetPixelShader(2);
        }
        r->ApplyCxform(cx);
        r->ApplyFillTexture(fill, 0);
    }
}
