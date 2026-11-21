// Candidate for 0x00A209A0 Renderer::ScaleformRenderer::DrawBitmaps. Check: python tools/daocheck.py <this file>

namespace Renderer {
class GDynamicVertexStream {
public:
    void DrawBitmaps(void* list, int start, int count);
};

}

class GTextureHandle {
public:
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
    virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
    virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
    virtual bool slot20();
};

class GTexture {
public:
    int pad0[0x28 / 4];
    float f28;
    float f2C;
    float f30;
    float f34;
    int pad1[(0x40 - 0x38) / 4];
    GTextureHandle* unk40;
    bool CallRecreate();
};

namespace Renderer {
class GTextureD3D9Impl : public GTexture {
public:
    int GetFormat();
};

class ScaleformRenderer {
public:
    class Device {
    public:
        virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
        virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
        virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11();
        virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
        virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
        virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
        virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27();
        virtual void slot28(); virtual void slot29(); virtual void slot30(); virtual void slot31();
        virtual void slot32(); virtual void slot33(); virtual void slot34(); virtual void slot35();
        virtual void slot36(); virtual void slot37(); virtual void slot38();
        virtual void slot39(int a, int b);
        virtual void slot40();
        virtual void SetSampleModeSlot(int stage, int mode, int value);
        virtual void slot42(); virtual void slot43(); virtual void slot44(); virtual void slot45();
        virtual void slot46(); virtual void slot47(); virtual void slot48(); virtual void slot49();
        virtual void slot50(); virtual void slot51(); virtual void slot52(); virtual void slot53();
        virtual void slot54(); virtual void slot55(); virtual void slot56(); virtual void slot57();
        virtual void slot58(); virtual void slot59(); virtual void slot60(); virtual void slot61();
        virtual void slot62(); virtual void slot63(); virtual void slot64(); virtual void slot65();
        virtual void slot66(); virtual void slot67(); virtual void slot68(); virtual void slot69();
        virtual void slot70();
        virtual void slot71(void* a, int b);
        virtual void slot72(); virtual void slot73(); virtual void slot74(); virtual void slot75();
        virtual void slot76(); virtual void slot77(); virtual void slot78();
        virtual void slot79(void* a, void* b, void* c, int d);
    };

    struct Rect {
        float a, b, c, d;
    };

    int pad0[0x38 / 4];
    Device* unk38;                       // 0x38
    int pad1[(0x48 - 0x3C) / 4];
    int shaderTable[(0x104 - 0x48) / 4]; // 0x48, stride 7 ints per index
    int currentPixelShader;              // 0x104
    int pad2[(0x20C - 0x108) / 4];
    float cxform[8];                     // 0x20C
    int unk22C;                          // 0x22C
    int pad3[(0x23C - 0x230) / 4];
    GDynamicVertexStream unk23C;         // 0x23C
    int pad4[(0x25C - 0x240) / 4];
    int unk25C;                          // 0x25C
    int pad5[(0x2F0 - 0x260) / 4];
    int stageSampleMode[8];              // 0x2F0

    void DrawBitmaps(void* list, int listSize, int start, int count, void* texture, void* matrix, void* cache);
    void ApplyBlendMode(int mode);
    void ApplySampleMode(int stage, int mode);
    void SetPixelShader(int index);
    void SetVertexShader(int index);
    void ApplyCxform(const float* cxform);
    void ApplyMatrix(void* matrix);
};

}

// FUNCTION: 0x00A209A0
void Renderer::ScaleformRenderer::DrawBitmaps(void* list, int listSize, int start, int count, void* texture, void* matrix, void* cache)
{
    GTextureD3D9Impl* tex = (GTextureD3D9Impl*)texture;
    if (list != 0 && tex != 0 && ((tex->unk40 != 0 && tex->unk40->slot20()) || tex->CallRecreate())) {
        ApplyBlendMode(stageSampleMode[2]);
        ApplySampleMode(0, 1);
        unk38->slot39(0xb, 1);
        int fmt = tex->GetFormat();
        if (fmt == 5) goto four;
        if (fmt == 14) goto four;
        if (fmt == 37) goto four;
        if (stageSampleMode[2] == 3 || stageSampleMode[2] == 6) goto six;
        SetPixelShader(5);
        goto end;
    six:
        SetPixelShader(6);
        goto end;
    four:
        SetPixelShader(4);
    end:;
        ApplyCxform(cxform);
        unk38->slot71(tex->unk40, 0);
        int idx = currentPixelShader;
        int v = shaderTable[idx * 7 + 3];
        if (v != 0) {
            Rect r;
            r.a = tex->f28;
            r.b = tex->f2C;
            r.c = tex->f30;
            r.d = tex->f34;
            unk38->slot79((void*)shaderTable[idx * 7], (void*)v, &r, 0x10);
        }
        unk38->SetSampleModeSlot(0, 0, 2);
        unk38->SetSampleModeSlot(0, 1, 2);
        unk25C = 1;
        SetVertexShader(1);
        ApplyMatrix(matrix);
        unk23C.DrawBitmaps(list, start, count);
        unk22C += count * 2;
    }
}
