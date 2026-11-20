#include <windows.h>

namespace Multithreading {
unsigned long GetCurrentThreadId();
}

extern unsigned int g_graphicsThreadId;

class GuiMovie;

struct GuiMovieVtbl {
    void (__thiscall *addRef)(void* self);
    void (__fastcall *release)(void* self, int zero);
};

class GuiMovie {
public:
    char pad0[8];
    GuiMovieVtbl* vt8;
};

class MovieRefPtr {
public:
    GuiMovie* p;
    __forceinline MovieRefPtr(GuiMovie* x)
    {
        if (x)
            x->vt8->addRef(x);
        p = x;
    }
    __forceinline MovieRefPtr(const MovieRefPtr& o)
    {
        if (o.p)
            o.p->vt8->addRef(o.p);
        p = o.p;
    }
    __forceinline ~MovieRefPtr()
    {
        if (p)
            p->vt8->release(p, 0);
    }
};

class GuiMovieRef {
public:
    MovieRefPtr movie;
    GuiMovieRef(MovieRefPtr m);
    MovieRefPtr& operator*() { return movie; }
};

class GuiMovieSet {
public:
    void Find(void** out, MovieRefPtr key);
    void FUN_005293d0(void** out, void** it);
};

namespace Eclipse {
class IGraphicsInternal {
public:
    char pad0[0xf4];
    GuiMovieSet movieSet;
    void RemoveGuiMovie(MovieRefPtr movie);
};
}

// FUNCTION: 0x00529B10
void Eclipse::IGraphicsInternal::RemoveGuiMovie(MovieRefPtr movie)
{
    if (Multithreading::GetCurrentThreadId() == g_graphicsThreadId && movie.p != 0) {
        void* it[3];
        void* out[3];
        movieSet.Find(it, *GuiMovieRef(movie));
        movieSet.FUN_005293d0(out, it);
    }
}
