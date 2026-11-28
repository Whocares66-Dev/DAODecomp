#include "GuiMovieSet.h" // verified class header (tools/adopt.py)
namespace Multithreading
{
unsigned GetCurrentThreadId();
}

extern unsigned g_graphicsThreadId;

struct GuiMovieVtbl
{
    void(__thiscall *addRef)(void *self);
    void(__fastcall *release)(void *self, int zero);
};

class MovieRefPtr
{
  public:
    GuiMovie *p;
    __forceinline MovieRefPtr(const MovieRefPtr &o)
    {
        if (o.p)
            (*(GuiMovieVtbl **)((char *)o.p + 8))->addRef(o.p);
        p = o.p;
    }
    __forceinline ~MovieRefPtr()
    {
        if (p)
            (*(GuiMovieVtbl **)((char *)p + 8))->release(p, 0);
    }
};

class GuiMovieRef
{
  public:
    MovieRefPtr movie;
    GuiMovieRef(MovieRefPtr m);
};

class GuiMovieEntry
{
  public:
    GuiMovieEntry(MovieRefPtr view, int layer, int rect);
    ~GuiMovieEntry();
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
};

struct GuiMovieTreeInsert
{
    void FUN_0052B440(const GuiMovieEntry &value);
};

struct GuiMovieFindResult
{
    void *set;
    void *node;
    bool found;
};

__forceinline GuiMovieFindResult FindMovie(GuiMovieSet &set, const MovieRefPtr &view)
{
    typedef PairIB (GuiMovieSet::*HeaderFind)(MovieRef);
    typedef void (GuiMovieSet::*CallerFind)(void *, MovieRefPtr);
    GuiMovieFindResult r;
    (set.*reinterpret_cast<CallerFind>(static_cast<HeaderFind>(&GuiMovieSet::Find)))(&r, GuiMovieRef(view).movie);
    return r;
}

namespace Eclipse
{
class IGraphicsInternal
{
  public:
    virtual void AddGuiMovie(MovieRefPtr view, int layer, int rect);
    char pad4[0xf0];
    GuiMovieSet guiMovies;
};
} // namespace Eclipse

// FUNCTION: 0x0052B490
void Eclipse::IGraphicsInternal::AddGuiMovie(MovieRefPtr view, int layer, int rect)
{
    if (view.p == 0)
        return;
    if (Multithreading::GetCurrentThreadId() == g_graphicsThreadId)
    {
        if (!FindMovie(guiMovies, view).found)
            reinterpret_cast<GuiMovieTreeInsert &>(guiMovies).FUN_0052B440(GuiMovieEntry(view, layer, rect));
    }
}
