// Candidate for 0x00518970 GuiMovie::MouseDown.

class MovieView {
public:
    void** vtbl;
    int pad0;
    void (__thiscall **cb)(void* self);
};

struct Ptr {
    MovieView* p;
    Ptr() : p(0) {}
    Ptr(const Ptr& o) : p(o.p) {}
    void Dispatch38(void* ev) {
        MovieView* q = p;
        ((void (__thiscall *)(void*, void*))(q->vtbl[38]))(q, ev);
    }
    ~Ptr() {
        if (p) {
            ((void (__fastcall *)(void*, void*))p->cb[1])(p, 0);
        }
    }
};

struct MouseEvent {
    int type;
    bool flag;
    float x;
    float y;
    float z;
    int idx;
    int w;
};

class GuiMovie {
public:
    int pad0[0x34 / 4];
    unsigned int flags;
    Ptr GetMovieView();
    void MouseDown(int button, int* pos, bool doubleClick);
};

// FUNCTION: 0x00518970
void GuiMovie::MouseDown(int button, int* pos, bool doubleClick) {
    MouseEvent ev;
    int idx = doubleClick ? button + 4 : button;
    int py = pos[1];
    int px = pos[0];
    ev.idx = idx;
    ev.x = (float)px;
    ev.y = (float)py;
    ev.flag = false;
    ev.type = 2;
    ev.z = 0.0f;
    ev.w = 0;
    GetMovieView().Dispatch38(&ev);
    flags |= 1u << (doubleClick ? button + 4 : button);
}
