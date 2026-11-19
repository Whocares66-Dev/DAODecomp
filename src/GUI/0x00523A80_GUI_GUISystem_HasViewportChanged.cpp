namespace GUI {

class GUIManager {
public:
    static GUIManager* Get();
    void* GetScreenRect(int* rect);
};

class GUISystem {
public:
    int pad0[0xf0 / 4];
    int rectLeft;
    int rectTop;
    int rectRight;
    int rectBottom;
    bool viewportFlag;
    bool HasViewportChanged();
};

}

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
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual bool vf48();
};

extern Graphics* g_graphics;

// FUNCTION: 0x00523A80
bool GUI::GUISystem::HasViewportChanged()
{
    int a[4];
    int b[4];
    GUI::GUIManager::Get()->GetScreenRect(a);
    bool cur = g_graphics->vf48();
    bool changed;
    if (rectLeft == a[0] && rectTop == a[1] && rectRight == a[2] && rectBottom == a[3] && viewportFlag == cur) {
        changed = false;
    } else {
        changed = true;
    }
    viewportFlag = cur;
    int* r = (int*)GUI::GUIManager::Get()->GetScreenRect(b);
    rectLeft = r[0];
    rectTop = r[1];
    rectRight = r[2];
    rectBottom = r[3];
    return changed;
}
