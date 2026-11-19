class MovieView;

struct Ptr {
    MovieView* p;
    Ptr() : p(0) {}
    Ptr(const Ptr& o) : p(o.p) {}
    ~Ptr();
};

class MovieView {
public:
    int pad0[1];
    void (__fastcall **cb)(void* self, int);
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74();
    virtual float vf78(float f, int i);
};

inline Ptr::~Ptr() {
    if (p) {
        p->cb[1](p, 0);
    }
}

class GuiMovie {
public:
    int pad0[0x104 / 4];
    int n104;
    Ptr GetMovieView();
};

class GuiFSCommand {
public:
    static void AdvanceFrame(GuiMovie* movie);
};

// FUNCTION: 0x0051CCC0
void GuiFSCommand::AdvanceFrame(GuiMovie* movie)
{
    if (movie->n104 < 2) {
        movie->GetMovieView().p->vf78(0.0f, 0);
        movie->n104 = movie->n104 + 1;
    }
}
