#include <windows.h>
#include <string.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const char* text);
    ~wstring();
};
}

class MovieView {
public:
    virtual void vf00();  virtual void vf04();  virtual void vf08();  virtual void vf0C();
    virtual void vf10();  virtual void vf14();  virtual void vf18();  virtual void vf1C();
    virtual void vf20();  virtual void vf24();  virtual void vf28();
    virtual void vf2C(const char* method, void* a, int c);
    virtual void vf30(int* out, const char* name);
    virtual void vf34();  virtual void vf38();  virtual void vf3C();  virtual void vf40();
    virtual void vf44();  virtual void vf48();  virtual void vf4C();  virtual void vf50();
    virtual void vf54();  virtual void vf58();  virtual void vf5C();  virtual void vf60();
    virtual void vf64();  virtual void vf68();  virtual void vf6C();  virtual void vf70();
    virtual void vf74();
    virtual float vf78(float t, unsigned int b);
    virtual void vf7C();  virtual void vf80();  virtual void vf84();  virtual void vf88();
    virtual void vf8C();  virtual void vf90();
    virtual void vf94();
    int pad0;
    void (__fastcall **cb)(void* self, int);
    void Release() { cb[1](this, 0); }
};

__forceinline void SetStopped(MovieView* view, int* args) {
    args[0] = 0;
    view->vf2C("_root.WaitingToBeStopped", args, 1);
}

struct Ptr {
    MovieView* p;
    Ptr() : p(0) {}
    ~Ptr() { if (p) p->Release(); }
};

class GUISystem {
public:
    virtual void vf00();  virtual void vf04();  virtual void vf08();  virtual void vf0C();
    virtual void vf10();  virtual void vf14();  virtual void vf18();  virtual void vf1C();
    virtual void vf20();  virtual void vf24();  virtual void vf28();  virtual void vf2C();
    virtual void vf30();  virtual void vf34();  virtual void vf38();  virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48(std::wstring* s);
};

extern GUISystem* g_GUISystem;

class GuiMovie {
public:
    char pad0[0x1c];
    MovieView* movieView;
    char pad0b[4];
    unsigned int flags;
    bool active;
    bool outroFlag;
    char pad1[0x30 - 0x2a];
    float timeScale;
    char pad2[0x101 - 0x34];
    bool outroStarted;
    char pad3[2];
    int n104;
    Ptr GetMovieView();
    void ProcessAddTokenObserverBatch();
    void ProcessRemoveTokenObserverBatch();
    void AddToRenderer();
    void Step(float dt, float dt2, bool gated);
};

// FUNCTION: 0x0051ADA0
void GuiMovie::Step(float dt, float dt2, bool gated)
{
    int zero = 0;
    if (!active) return;
    if (gated && !(flags & 0x10)) return;
    if (movieView != (MovieView*)zero) {
        float f = (flags & 8) ? dt2 : dt;
        bool b = (flags & 2) == 0;
        if (f > 1.0f) b = 0;
        movieView->vf94();
        dt2 = timeScale * f;
        movieView->vf78(dt2, b);
        n104 = zero;
        ProcessRemoveTokenObserverBatch();
        ProcessAddTokenObserverBatch();
    }
    if (!outroFlag) AddToRenderer();
    if (!gated && outroStarted) {
        struct Res { int a; int b; const char* s; int unkC; };
        Res res;
        res.a = zero;
        {
            GetMovieView().p->vf30(&res.a, "_root.WaitingToBeStopped");
        }
        if (res.a == 4) {
            const char* s = res.s;
            if (strlen(s) != 0) {
                int args[4];
                GUISystem* gs = g_GUISystem;
                {
                    gs->vf48(&std::wstring(s));
                }
                {
                    SetStopped(GetMovieView().p, args);
                }
            }
        }
    }
}

