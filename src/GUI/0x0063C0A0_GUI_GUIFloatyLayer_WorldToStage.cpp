namespace GUI {
class GUIManager {
public:
    static GUIManager* Get();
    void* GetScreenRect(int* rect);
};
}

class Stub {
public:
    void* GetDword_0xC0();
};

class RenderTarget {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void WorldToScreen(void* v, float* x, float* y, bool* onScreen);
};

class Graphics {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual RenderTarget* GetRenderTarget();
};

extern Graphics* g_graphics;

__declspec(align(16)) struct Vec4f {
    float x, y, z, w;
};

struct IntRect {
    int l, t, r, b;
};

namespace GUI {
class GUIFloatyLayer {
public:
    int pad0[6];
    int unk18;
    int unk1C;
    void WorldToStage(const float* worldPos, float* x, float* y, bool* onScreen);
};
}

// FUNCTION: 0x0063C0A0
void GUI::GUIFloatyLayer::WorldToStage(const float* worldPos, float* x, float* y, bool* onScreen)
{
    RenderTarget* rt = g_graphics->GetRenderTarget();
    Stub* s = (Stub*)rt;
    void* p = s->GetDword_0xC0();
    if (p != 0) {
        Vec4f v;
        v.x = worldPos[0];
        v.y = worldPos[1];
        v.z = worldPos[2];
        v.w = 1.0f;
        ((RenderTarget*)p)->WorldToScreen(&v, x, y, onScreen);
        if (this->unk18 > 0 && this->unk1C > 0) {
            IntRect* rect = (IntRect*)&v;
            GUI::GUIManager::Get()->GetScreenRect((int*)rect);
            *x = (*x / (float)rect->r) * (float)this->unk18;
            *y = (*y / (float)rect->b) * (float)this->unk1C;
        }
    }
}
