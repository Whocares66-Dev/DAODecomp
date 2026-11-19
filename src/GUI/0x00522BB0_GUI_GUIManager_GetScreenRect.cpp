class GraphicsDevice {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual int unk3C();
    virtual int unk40();
    __forceinline int GetHeight() { return unk3C(); }
    __forceinline int GetWidth() { return unk40(); }
};

extern GraphicsDevice* g_graphics;

struct Rect {
    int l, t, r, b;
    __forceinline void Fill(GraphicsDevice* g) { int h = g->unk3C(); int w = g->unk40(); Set(0, 0, w, h); }
    __forceinline void Set(int a, int c, int d, int e) { b = e; l = a; t = c; r = d; }
};

namespace GUI {
class GUIManager {
public:
    static void* __stdcall GetScreenRect(int* rect);
};
}

// FUNCTION: 0x00522BB0
void* __stdcall GUI::GUIManager::GetScreenRect(int* rect)
{
    ((Rect*)rect)->Fill(g_graphics);
    return rect;
}
