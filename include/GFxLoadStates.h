#pragma once
#include "gfx/GRefCount.h"
#include <windows.h>
#include "GFxLoaderImpl.h"
#include "GFxMovieDefBindStates.h"
struct RefVtable
{
    void *unk0;
    void(__fastcall *release)(void *, int);
};
struct Ref
{
    char pad[8];
    RefVtable *vt;
};
template <class T> struct LoadStatesPtr
{
    T *p;
    ~LoadStatesPtr()
    {
        if (p)
            ((Ref *)p)->vt->release(p, 0);
    }
};
struct Block
{
    char pad[8];
    LONG refs;
};
struct BlockPtr
{
    int *p;
    ~BlockPtr()
    {
        Block *q = (Block *)p;
        LONG n = InterlockedExchangeAdd(&q->refs, -1) - 1;
        if (!n)
            GMemory::Free(q);
    }
};
struct Array
{
    void *p;
    int count, capacity;
    void FUN_00918730(int);
    ~Array()
    {
        FUN_00918730(0);
        if (p)
            GMemory::Free(p);
    }
};
class GFxLoadStates : public GRefCountBase<GFxLoadStates>
{
  public:
    GFxLoadStates() throw();
    GFxLoadStates(GFxLoaderImpl *, GFxSharedState *, GFxMovieDefBindStates *) throw();
    virtual ~GFxLoadStates() throw();
    LoadStatesPtr<GFxMovieDefBindStates> unk10;
    LoadStatesPtr<GFxLog> pLog; // state 4 (the SDK's pLog)
    LoadStatesPtr<GRefCountBaseImpl> unk18, unk1C, unk20, unk24, unk28, unk2C, unk30, unk34, unk38;
    LoadStatesPtr<GFxLoaderImpl> unk3C;
    BlockPtr unk40;
    volatile unsigned char unk44;
    Array arr;
};
