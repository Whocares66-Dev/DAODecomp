struct GRefCountBaseImpl {
    int vptr;
    int pad04[3];
    GRefCountBaseImpl();
    void SetRefCountMode(int mode);
};

struct GFxRenderConfig : GRefCountBaseImpl {
    static int vftable;
    int refCountMode;
    int unk14;
    volatile float unk18;
    void* unk1C;
    float unk20;
    int unk24;
    int unk28;
    GFxRenderConfig(void* a, int b, int c);
};

namespace GFxState { extern int vftable; }
extern float DAT_00AE7540;

// FUNCTION: 0x0090E640
GFxRenderConfig::GFxRenderConfig(void* a, int b, int c) : GRefCountBaseImpl() {
    vptr = (int)&GFxState::vftable;
    refCountMode = 1;
    SetRefCountMode(1);
    vptr = (int)&GFxRenderConfig::vftable;
    unk14 = 0;
    unk18 = 1.0f;
    unk20 = DAT_00AE7540;
    unk1C = a;
    unk24 = b;
    unk28 = c;
}
