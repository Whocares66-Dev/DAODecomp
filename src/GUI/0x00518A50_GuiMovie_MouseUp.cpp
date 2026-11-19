// Candidate for 0x00518A50 GuiMovie::MouseUp.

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
    unsigned int flags34;
    Ptr GetMovieView();
    void MouseUp(int button, int* pos);
};

// FUNCTION: 0x00518A50
void GuiMovie::MouseUp(int button, int* pos) {
    unsigned int bit1 = 1u << button;
    unsigned int bit2 = 1u << (button + 4);
    if (flags34 & bit2) {
        MouseEvent ev;
        int py = pos[1];
        int px = pos[0];
        ev.idx = button + 4;
        ev.x = (float)px;
        ev.y = (float)py;
        ev.flag = false;
        ev.type = 3;
        ev.z = 0.0f;
        ev.w = 0;
        GetMovieView().Dispatch38(&ev);
        flags34 &= (bit2 == 0);
    }
    MouseEvent ev2;
    int py2 = pos[1];
    int px2 = pos[0];
    ev2.x = (float)px2;
    ev2.flag = false;
    ev2.type = 3;
    ev2.y = (float)py2;
    ev2.idx = button;
    ev2.z = 0.0f;
    ev2.w = 0;
    GetMovieView().Dispatch38(&ev2);
    flags34 &= (bit1 == 0);
}
