#include "gfx/GRefCount.h"
#include <new>
#include "GFxResource.h"   // verified class header (tools/adopt.py)
#include "GFxLoadStates.h" // verified class header (tools/adopt.py)
struct GFxResourceData
{
    struct Interface
    {
        virtual void vf0();
        virtual void vf4();
        virtual void Release(void *);
    };
    Interface *iface;
    void *key;
    GFxResourceData(const GFxResourceData &);
    void Clear()
    {
        if (iface)
            iface->Release(key);
    }
};
GFxResourceData FUN_00917AE0(int, int, int, int, int, int);
struct GFxMovieDataDef : GFxResource
{
    struct ResourceKey
    {
        int a, b;
    };
    struct LoadTaskData
    {
        void FUN_0091C750(int, GFxResource *, int);
    };
    char pad[0x10];
    LoadTaskData *unk1C;
    GFxMovieDataDef(const ResourceKey &, int, int) throw();
};
struct GFxMovieDefImpl
{
    GFxMovieDefImpl(int *, int *, int *, int, int *, int) throw();
};
__forceinline GFxMovieDefImpl *makeMovie(void *p, int *a, int *b, int *c, int *d)
{
    return ::new (p) GFxMovieDefImpl(a, b, c, 0, d, 1);
}
struct LoadStateOperations
{
    void FUN_0091DCE0(GFxMovieDataDef *);
};
__forceinline GFxLoadStates *makeStates(void *p, int a, void *b)
{
    return ::new (p) GFxLoadStates((GFxLoaderImpl *)a, (GFxSharedState *)b, 0);
}
struct Context
{
    char pad0[0x1c];
    int *unk1C;
};
struct Owner
{
    char pad0[0x14];
    int unk14;
};
struct Outer
{
    char pad0[0x28];
    Owner *unk28;
    char pad2C[0x94];
    Context *unkC0;
    GFxMovieDefImpl *FUN_0094E140(GFxResource *, int, int, GFxLoadStates *);
};
// Creates a movie definition from a resource and optional load states.
// FUNCTION: 0x0094E140
GFxMovieDefImpl *Outer::FUN_0094E140(GFxResource *image, int mode, int arg, GFxLoadStates *states)
{
    GFxMovieDefImpl *result = 0;
    GFxLoadStates *local = 0;
    if (!states)
    {
        void *p = GMemory::Alloc(0x54);
        GFxLoadStates *tmp;
        if (p)
        {
            ((int *)p)[1] = 0x56471e89;
            ((unsigned *)p)[2] = 0x9fe1234a;
            tmp = makeStates(p, unk28->unk14, unkC0 ? (char *)unkC0 + 0x10 : 0);
        }
        else
            tmp = 0;
        local = tmp;
        states = tmp;
    }
    if (image)
    {
        GFxResourceData data = FUN_00917AE0(arg, 0, 0, 0, 0, 0);
        void *p = GMemory::Alloc(0x20);
        GFxMovieDataDef *movie = p ? ::new (p) GFxMovieDataDef(*(GFxMovieDataDef::ResourceKey *)&data, 2, arg) : 0;
        if (!movie)
        {
            data.Clear();
            if (local)
                local->Release();
            return 0;
        }
        movie->unk1C->FUN_0091C750(0, image, mode);
        ((LoadStateOperations *)states)->FUN_0091DCE0(movie);
        p = GMemory::Alloc(0x20);
        result = p ? makeMovie(p, (int *)movie, (int *)states->unk10.p, (int *)states->unk3C.p, unkC0->unk1C) : 0;
        movie->Release();
        data.Clear();
    }
    if (local)
        local->Release();
    return result;
}
