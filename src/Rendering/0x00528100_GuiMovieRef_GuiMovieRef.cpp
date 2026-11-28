class GuiMovie;

struct GuiMovieVtbl
{
    void(__thiscall *addRef)(void *self);
    void(__fastcall *release)(void *self, int zero);
};

class GuiMovie
{
  public:
    char pad0[8];
    GuiMovieVtbl *vt8;
};

class MovieRefPtr
{
  public:
    GuiMovie *p;
    __forceinline MovieRefPtr(GuiMovie *x) : p(x)
    {
    }
    ~MovieRefPtr();
};

class GuiMovieRef
{
  public:
    GuiMovie *movie;
    GuiMovieRef(MovieRefPtr m);
};

__forceinline MovieRefPtr::~MovieRefPtr()
{
    if (p)
        p->vt8->release(p, 0);
}

// FUNCTION: 0x00528100
GuiMovieRef::GuiMovieRef(MovieRefPtr m)
{
    if (m.p)
        m.p->vt8->addRef(m.p);
    movie = m.p;
}
