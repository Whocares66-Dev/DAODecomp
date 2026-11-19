namespace Renderer {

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
        virtual void slot36(); virtual void slot37(); virtual void slot38(); virtual void slot39();
        virtual void slot40(); virtual void slot41(); virtual void slot42(); virtual void slot43();
        virtual void slot44(); virtual void slot45(); virtual void slot46(); virtual void slot47();
        virtual void slot48(); virtual void slot49(); virtual void slot50(); virtual void slot51();
        virtual void slot52(); virtual void slot53(); virtual void slot54(); virtual void slot55();
        virtual void slot56(); virtual void slot57(); virtual void slot58(); virtual void slot59();
        virtual void slot60(); virtual void slot61(); virtual void slot62(); virtual void slot63();
        virtual void slot64(); virtual void slot65(); virtual void slot66(); virtual void slot67();
        virtual void slot68(); virtual void slot69(); virtual void slot70(); virtual void slot71();
        virtual void slot72(); virtual void slot73(); virtual void slot74(); virtual void slot75();
        virtual void slot76(); virtual void slot77(); virtual void slot78();
        virtual void slot79(void* a, void* b, void* c, int d);
    };

    int pad0[0x38 / 4];
    Device* unk38;
    int pad1[(0x104 - 0x3C) / 4];
    int currentPixelShader;               // 0x104
    int pad2[(0x2F8 - 0x108) / 4];
    int unk2F8;

    void ApplyColor(unsigned int color);
};

}

struct ColorFrame {
    float a;
    float r;
    float g;
    float b;
    float a2;
};

// FUNCTION: 0x00A203C0
void Renderer::ScaleformRenderer::ApplyColor(unsigned int color)
{
    ColorFrame f;
    f.a = (float)(int)(color >> 24) * 0.003921568859368563;
    f.r = (float)(int)(unsigned char)(color >> 16) * 0.003921568859368563;
    f.g = (float)(int)(unsigned char)(color >> 8) * 0.003921568859368563;
    f.b = (float)(int)(unsigned char)color * 0.003921568859368563;
    f.a2 = f.a;
    if (unk2F8 == 3 || unk2F8 == 6) {
        f.r = (f.r - 1.0f) * f.a + 1.0f;
        f.g = (f.g - 1.0f) * f.a + 1.0f;
        f.b = (f.b - 1.0f) * f.a + 1.0f;
    }
    Device* dev = unk38;
    int idx = currentPixelShader;
    char* base = (char*)this + idx * 28;
    dev->slot79(*(void**)(base + 0x48), *(void**)(base + 0x4c), &f.r, 0x10);
}
