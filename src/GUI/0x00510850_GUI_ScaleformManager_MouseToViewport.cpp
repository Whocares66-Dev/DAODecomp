// Candidate for 0x00510850 GUI::ScaleformManager::MouseToViewport.

class Input {
public:
    static Input* Get();
    void AxisPair(int* a, int* b);
};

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

namespace GUI {
class ScaleformManager {
public:
    static int* MouseToViewport(int* p);
};
}

// FUNCTION: 0x00510850
int* GUI::ScaleformManager::MouseToViewport(int* p) {
    int local = 0x2b;
    Input::Get()->AxisPair(p, &local);
    ViewportRect* r = g_graphics->GetViewport();
    if (r == 0 || !r->enabled) {
        return p;
    }
    if (p[0] >= r->x28 && p[1] <= r->x30 + r->x28 && p[1] >= r->x2c && p[1] <= r->x34 + r->x2c) {
        p[0] = p[0] - r->x28;
        p[1] = p[1] - r->x2c;
        return p;
    }
    p[1] = -1;
    p[0] = -1;
    return p;
}
