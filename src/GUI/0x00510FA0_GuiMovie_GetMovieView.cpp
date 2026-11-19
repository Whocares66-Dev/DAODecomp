class MovieView {
public:
    int pad0[2];
    void (__thiscall **cb)(void* self);
    void AddRef() { (**cb)(this); }
};

struct Ptr {
    MovieView* p;
    Ptr() : p(0) {}
    Ptr(const Ptr& o) : p(o.p) {}
};

class GuiMovie {
public:
    int pad0[0x1c / 4];
    MovieView* movieView;
    Ptr GetMovieView();
};

// FUNCTION: 0x00510FA0
Ptr GuiMovie::GetMovieView() {
    Ptr r;
    MovieView* volatile dead = 0;
    if (movieView) movieView->AddRef();
    r.p = movieView;
    return Ptr(r);
}
