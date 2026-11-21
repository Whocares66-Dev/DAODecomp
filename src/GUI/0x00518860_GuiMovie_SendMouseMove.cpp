class MovieView {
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
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void Post(void* ev);
    int pad4;
    void (__fastcall **cb)(void* self, int);
    void Release() { (*(cb + 1))(this, 0); }
};

struct Ptr {
    MovieView* p;
    Ptr() : p(0) {}
    Ptr(const Ptr& o) : p(o.p) {}
    ~Ptr() {
        if (p) {
            void (__fastcall* fn)(void*, int) = p->cb[1];
            fn(p, 0);
        }
    }
    MovieView* operator->() const { return p; }
};

struct MouseMoveEvent {
    int type;
    bool flag;
    float x;
    float y;
    float z;
    int c;
    int d;

};

class GuiMovie {
public:
    char pad0[0x38];
    int state;
    Ptr GetMovieView();
    void SendMouseMove(int* pos, bool doubleClick);
};

// FUNCTION: 0x00518860
void GuiMovie::SendMouseMove(int* pos, bool doubleClick) {
    if (doubleClick && state != 1) {
        if (pos[0] != -1) {
            if (pos[1] != -1) {
                int x = pos[0];
                int y = pos[1];
                MouseMoveEvent storage;
                MouseMoveEvent &ev = storage;
                ev.x = (float)x;
                ev.flag = false;
                ev.type = 1;
                ev.y = (float)y;
                ev.z = 0.0f;
                ev.c = 0;
                ev.d = 0;
                GetMovieView()->Post(&ev);
                return;
            }
        }
    }
    MouseMoveEvent storage2;
    MouseMoveEvent &ev2 = storage2;
    ev2.flag = false;
    ev2.type = 1;
    ev2.x = -999.0f;
    ev2.y = -999.0f;
    ev2.z = 0.0f;
    ev2.c = 0;
    ev2.d = 0;
    GetMovieView()->Post(&ev2);
}



