#include "Graphics.h"  // verified class header (tools/adopt.py)
class MovieView {
public:
    int pad0[2];
    void (__thiscall **cb)(void* self);
    void AddRef() { (**cb)(this); }
};

struct Ptr {
    MovieView* p;
    Ptr() : p(0) {}
    ~Ptr();
    Ptr(const Ptr& o) { if (o.p) o.p->AddRef(); p = o.p; }
};

namespace Eclipse {
class IGraphicsInternal {
public:
    virtual void vf0();  virtual void vf1();  virtual void vf2();  virtual void vf3();
    virtual void vf4();  virtual void vf5();  virtual void vf6();  virtual void vf7();
    virtual void vf8();  virtual void vf9();  virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27();
    virtual void vf28(); virtual void vf29(); virtual void vf30(); virtual void vf31();
    virtual void vf32(); virtual void vf33(); virtual void vf34(); virtual void vf35();
    virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39();
    virtual void vf40(); virtual void vf41(); virtual void vf42(); virtual void vf43();
    virtual void vf44(); virtual void vf45(); virtual void vf46(); virtual void vf47();
    virtual void vf48(); virtual void vf49(); virtual void vf50(); virtual void vf51();
    virtual void RemoveGuiMovie(Ptr p);
};

}

class GuiMovie {
public:
    int pad0[0x1c / 4];
    Ptr movieView;
    char pad1[0x29 - 0x20];
    bool outroStarted;
    void RemoveFromRenderer();
};

extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x005187F0
void GuiMovie::RemoveFromRenderer() {
    outroStarted = false;
    Eclipse::IGraphicsInternal* g = g_graphics;
    if (g) {
        g->RemoveGuiMovie(Ptr(movieView));
    }
}
