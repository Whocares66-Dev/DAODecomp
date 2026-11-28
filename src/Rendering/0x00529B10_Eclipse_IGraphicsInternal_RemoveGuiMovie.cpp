#include <windows.h>
#include "GuiMovieSet.h" // verified class header (tools/adopt.py)

namespace Multithreading
{
unsigned long GetCurrentThreadId();
}

extern unsigned int g_graphicsThreadId;

class MovieRefPtr
{
  public:
    GuiMovie *p;
    __forceinline MovieRefPtr(GuiMovie *x)
    {
        if (x)
            (**(void(__thiscall ***)(void *))((char *)x + 8))(x);
        p = x;
    }
    __forceinline MovieRefPtr(const MovieRefPtr &o)
    {
        if (o.p)
            (**(void(__thiscall ***)(void *))((char *)o.p + 8))(o.p);
        p = o.p;
    }
    __forceinline ~MovieRefPtr()
    {
        if (p)
            ((void(__fastcall *)(void *, int))(*(void ***)((char *)p + 8))[1])(p, 0);
    }
};

class GuiMovieRef
{
  public:
    MovieRefPtr movie;
    GuiMovieRef(MovieRefPtr m);
    MovieRefPtr &operator*()
    {
        return movie;
    }
};

struct GuiMovieEntry;
struct GuiMovieSetErase
{
    PairIB FUN_005293D0(PairIB *);
};

namespace Eclipse
{
class IGraphicsInternal
{
  public:
    char pad0[0xf4];
    GuiMovieSet movieSet;
    void RemoveGuiMovie(MovieRefPtr movie);
};
} // namespace Eclipse

// FUNCTION: 0x00529B10
void Eclipse::IGraphicsInternal::RemoveGuiMovie(MovieRefPtr movie)
{
    if (Multithreading::GetCurrentThreadId() == g_graphicsThreadId && movie.p != 0)
    {
        typedef PairIB (GuiMovieSet::*FindMovie)(MovieRef);
        typedef void (GuiMovieSet::*FindPointer)(void *, MovieRefPtr);
        void *it[3];
        (movieSet.*reinterpret_cast<FindPointer>(static_cast<FindMovie>(&GuiMovieSet::Find)))(it, *GuiMovieRef(movie));
        reinterpret_cast<GuiMovieSetErase *>(&movieSet)->FUN_005293D0(reinterpret_cast<PairIB *>(it));
    }
}
