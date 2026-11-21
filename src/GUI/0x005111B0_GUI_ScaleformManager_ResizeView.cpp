// Candidate for 0x005111B0 GUI::ScaleformManager::ResizeView.

struct ViewportRect {
    char pad0[0x24];
    bool enabled;
    int x28;
    int x2c;
    int x30;
    int x34;
};

class GraphicsDevice {
public:
    virtual void* unk00();
    virtual void* unk04();
    virtual void* unk08();
    virtual void* unk0C();
    virtual void* unk10();
    virtual void* unk14();
    virtual void* unk18();
    virtual void* unk1C();
    virtual void* unk20();
    virtual void* unk24();
    virtual void* unk28();
    virtual void* unk2C();
    virtual void* unk30();
    virtual void* unk34();
    virtual void* unk38();
    virtual void* unk3C();
    virtual void* unk40();
    virtual void* unk44();
    virtual void* unk48();
    virtual void* unk4C();
    virtual void* unk50();
    virtual void* unk54();
    virtual void* unk58();
    virtual void* unk5C();
    virtual void* unk60();
    virtual void* unk64();
    virtual void* unk68();
    virtual void* unk6C();
    virtual void* unk70();
    virtual void* unk74();
    virtual void* unk78();
    virtual void* unk7C();
    virtual void* unk80();
    virtual void* unk84();
    virtual void* unk88();
    virtual void* unk8C();
    virtual void* unk90();
    virtual void* unk94();
    virtual void* unk98();
    virtual void* unk9C();
    virtual void* unkA0();
    virtual void* unkA4();
    virtual void* unkA8();
    virtual void* unkAC();
    virtual void* unkB0();
    virtual void* unkB4();
    virtual void* unkB8();
    virtual void* unkBC();
    virtual void* unkC0();
    virtual void* unkC4();
    virtual ViewportRect* GetViewport();
};

extern GraphicsDevice* g_graphics;

class GraphicsDriver {
public:
    virtual void* unk00();
    virtual void* unk04();
    virtual void* unk08();
    virtual void* unk0C();
    virtual void* unk10();
    virtual void* unk14();
    virtual void* unk18();
    virtual void* unk1C();
    virtual void* unk20();
    virtual void* unk24();
    virtual void* unk28();
    virtual void* unk2C();
    virtual void* unk30();
    virtual void* unk34();
    virtual void* unk38();
    virtual void* unk3C();
    virtual void* unk40();
    virtual void* unk44();
    virtual void* unk48();
    virtual void* unk4C();
    virtual void* unk50();
    virtual void* unk54();
    virtual void* unk58();
    virtual void* unk5C();
    virtual void* unk60();
    virtual void* unk64();
    virtual void* unk68();
    virtual void* unk6C();
    virtual void* unk70();
    virtual void* unk74();
    virtual void* unk78();
    virtual void* unk7C();
    virtual void* unk80();
    virtual void* unk84();
    virtual void* unk88();
    virtual void* unk8C();
    virtual void* unk90();
    virtual void* unk94();
    virtual void* unk98();
    virtual void* unk9C();
    virtual void* unkA0();
    virtual void* unkA4();
    virtual void* unkA8();
    virtual void* unkAC();
    virtual void* unkB0();
    virtual void* unkB4();
    virtual void* unkB8();
    virtual void* unkBC();
    virtual void* unkC0();
    virtual void* unkC4();
    virtual void* unkC8();
    virtual void* unkCC();
    virtual void* unkD0();
    virtual void* unkD4();
    virtual void* unkD8();
    virtual void* unkDC();
    virtual void* unkE0();
    virtual void* unkE4();
    virtual void* unkE8();
    virtual void* unkEC();
    virtual void* unkF0();
    virtual void* unkF4();
    virtual void* unkF8();
    virtual void* unkFC();
    virtual void* unk100();
    virtual void* unk104();
    virtual void* unk108();
    virtual void* unk10C();
    virtual void* unk110();
    virtual void* unk114();
    virtual void* unk118();
    virtual void* unk11C();
    virtual void* unk120();
    virtual void* unk124();
    virtual void* unk128();
    virtual void* unk12C();
    virtual void* unk130();
    virtual void* unk134();
    virtual void* unk138();
    virtual void* unk13C();
    virtual void* unk140();
    virtual void* unk144();
    virtual void* unk148();
    virtual void* unk14C();
    virtual void* unk150();
    virtual void* unk154();
    virtual void* unk158();
    virtual void* unk15C();
    virtual void* unk160();
    virtual void* unk164();
    virtual void* unk168();
    virtual void* unk16C();
    virtual void* unk170();
    virtual void* unk174();
    virtual void* unk178();
    virtual void* unk17C();
    virtual void* unk180();
    virtual float GetZoom();
};

class Graphics {
public:
    static void* __cdecl GetCurrentDriver();
};

class GFxMovieView {
public:
    virtual void* unk00();
    virtual void* unk04();
    virtual void* unk08();
    virtual void* unk0C();
    virtual void* unk10();
    virtual void* unk14();
    virtual void* unk18();
    virtual void* unk1C();
    virtual void* unk20();
    virtual void* unk24();
    virtual void* unk28();
    virtual void* unk2C();
    virtual void* unk30();
    virtual void* unk34();
    virtual void* unk38();
    virtual void* unk3C();
    virtual void* unk40();
    virtual void* unk44();
    virtual void* unk48();
    virtual void* unk4C();
    virtual void SetViewRect(void* rect);
    virtual void unk54();
    virtual void SetViewAlign(int a);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    char pad0[0x259];
    bool unk259;
};

namespace GUI {
class GUIManager {
public:
    static GUIManager* __cdecl Get();
    void* GetScreenRect(int* rect);
};

class ScaleformManager {
public:
    static void __stdcall ResizeView(void* gfxMovieView);
};
}

struct ViewParams {
    int w;
    int h;
    int z8;
    int zc;
    int w2;
    int h2;
    int z18;
    int z1c;
    int z20;
    int z24;
    float drv;
    float scale;
    int z30;
};





// FUNCTION: 0x005111B0
void __stdcall GUI::ScaleformManager::ResizeView(void* gfxMovieView) {
    static float s_aspect4x3 = 4.0f / 3.0f;
    static const double s_stageHeight = 768.0;
    if (gfxMovieView == 0) {
        return;
    }
    ViewportRect* vp = g_graphics->GetViewport();
    int rect[4];
    GUIManager::Get()->GetScreenRect(rect);
    if (vp->enabled) {
        rect[0] = vp->x28;
        rect[1] = vp->x2c;
        rect[2] = vp->x30;
        rect[3] = vp->x34;
    }
    int w = rect[2];
    int h = rect[3];
    float drv;
    float s = 1.0f;
    if (EclipseGame::Get() == 0 || EclipseGame::Get()->unk259) {
        drv = 1.0f;
    } else {
        GraphicsDriver* d = (GraphicsDriver*)Graphics::GetCurrentDriver();
        drv = d->GetZoom();
    }
    if (w < 0x400 || h < 0x300) {
        float fw = (float)w;
        float fh = (float)h;
        float r = fw / fh;
        if (r > s_aspect4x3) {
            s = (float)(s_stageHeight / fh);
        } else {
            s = (float)(1024.0 / fw);
        }
    }
    ViewParams p;
    p.scale = 1.0f;
    p.drv = 1.0f;
    p.w = w;
    p.h = h;
    p.z8 = 0;
    p.zc = 0;
    p.w2 = w;
    p.h2 = h;
    p.z30 = 0;
    p.z24 = 0;
    p.z20 = 0;
    p.z1c = 0;
    p.z18 = 0;
    if (vp->enabled) {
        p.w = vp->x30;
        p.h = vp->x34;
        p.w2 = vp->x30;
        p.h2 = vp->x34;
        p.zc = vp->x2c;
        p.z8 = vp->x28;
    }
    p.drv = s;
    p.scale = drv;
    GFxMovieView* mv = (GFxMovieView*)gfxMovieView;
    mv->SetViewAlign(0);
    mv->SetViewRect(&p);
}




