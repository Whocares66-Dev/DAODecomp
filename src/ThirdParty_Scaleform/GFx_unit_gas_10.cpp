#include "gfx/GMatrix2D.h"
#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)
#include "GFxKeyboardState.h"
#include <new>
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#include "gfx/GRefCount.h"
#include <string.h>

// From src/ThirdParty_Scaleform/0x0095AB60_GFxMovieRoot_GFxMovieRoot.cpp
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

unsigned __int64 FUN_0041A9D0();
int *__fastcall FUN_0094F0F0(int *);
void *__fastcall FUN_0094D2C0(void **);
__declspec(noinline) int *__fastcall FUN_00951670(void *object)
{
    int *p = (int *)object;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    ((float *)p)[9] = 0.0;
    ((unsigned char *)p)[0x2c] &= 0xe0;
    ((float *)p)[8] = 0.0;
    p[10] = 0;
    p[7] = 0;
    p[6] = 0;
    return p;
}
struct AllocationHeader
{
    int unk0;
    unsigned marker1;
    unsigned marker2;
    __forceinline void Initialize()
    {
        marker1 = 0x56471e89;
        marker2 = 0x9fe1234a;
    }
};

struct StateBlock
{
    StateBlock();
};
struct GFxSharedState
{
    GFxSharedState()
    {
    }
    virtual GFxSharedState *GetSharedImpl();
    virtual ~GFxSharedState() throw();
    virtual void FUN_0090C2C0();
    virtual void GetStateAddRef();
    virtual void FUN_0090C300();
};
struct GFxFontManagerStates : GRefCountBaseImpl, GFxSharedState
{
    virtual ~GFxFontManagerStates() throw();
    virtual GFxSharedState *GetSharedImpl();
    virtual void GetStateAddRef();
    int unk14, unk18, unk1C, unk20;
    GFxSharedState *unk24;
    __forceinline GFxFontManagerStates(GFxSharedState *p) : unk14(0), unk18(0), unk1C(0), unk20(0), unk24(p)
    {
    }
};
__forceinline void release(void *p)
{
    if (p)
        ((void(__fastcall *)(void *, int))((void ***)p)[2][1])(p, 0);
}

struct GFxSharedStateImpl : GRefCountBaseImpl, GFxSharedState
{
    GFxSharedStateImpl(int *) throw();
};
class GFxMovieRoot;
struct MovieRootVisitor
{
    MovieRootVisitor *FUN_0093BF20(GFxMovieRoot *);
};
class GFxMovieDefImpl;
class GFxCharacter;
class __declspec(novtable) GFxMovieView : public GRefCountBaseImpl, public GFxSharedState
{
};
class GFxActionPriority
{
};
class GFxMovieRoot : public GFxMovieView, public GFxActionPriority
{
  public:
    int pad14[1];
    struct Level
    {
        int level;
        GFxCharacter *entity;
    };
    Level *volatile list;
    volatile int count;
    volatile int unk20;
    int unk24;
    GFxMovieDefImpl *volatile unk28;
    int pad2C[2];
    volatile unsigned char unk34;
    unsigned char pad35[3];
    struct
    {
        int unk38;
        int unk3C;
        int unk40;
        int unk44;
        int unk48;
        int unk4C;
        int unk50;
        int unk54;
        int unk58;
        int unk5C;
        float unk60;
        float unk64;
        int unk68;

        __forceinline void Reset()
        {
            unk60 = unk64 = 1.0f;
            unk38 = 0;
            unk3C = 0;
            unk44 = 0;
            unk40 = 0;
            unk4C = 1;
            unk48 = 1;
            unk5C = 0;
            unk58 = 0;
            unk54 = 0;
            unk50 = 0;
            unk68 = 0;
        }
    } viewport;
    volatile float unk6C;
    float unk70;
    float unk74;
    float unk78;
    float unk7C;
    int unk80;
    int unk84;
    int pad88[4];
    volatile float unk98;
    volatile float unk9C;
    float unkA0;
    float unkA4;
    int padA8[6];
    GFxSharedStateImpl *unkC0;
    unsigned char unkC4;
    unsigned char padC5[3];
    int unkC8;
    int unkCC;
    int unkD0;
    int unkD4;
    GFxFontManagerStates *unkD8;
    int unkDC;
    int unkE0;
    unsigned char unkE4;
    unsigned char unkE5;
    unsigned char unkE6;
    unsigned char unkE7;
    unsigned char unkE8;
    unsigned char padE9[3];
    float unkEC;
    float unkF0;
    float unkF4;
    int padF8[511];
    unsigned char unk8F4;
    unsigned char unk8F5;
    unsigned char unk8F6;
    unsigned char unk8F7;
    int pad8F8[48];
    volatile int unk9B8;
    volatile int unk9BC;
    volatile unsigned char unk9C0;
    unsigned char pad9C1[3];
    int unk9C4;
    unsigned char unk9C8;
    unsigned char unk9C9;
    unsigned char unk9CA;
    unsigned char unk9CB;
    unsigned char unk9CC;
    unsigned char pad9CD[3];
    GFxKeyboardState *volatile unk9D0;
    MovieRootVisitor *volatile unk9D4;
    int unk9D8;
    volatile unsigned char unk9DC;
    unsigned char pad9DD[15];
    int unk9EC;
    int unk9F0;
    volatile int unk9F4;
    volatile unsigned char unk9F8;
    volatile unsigned char unk9F9;
    unsigned char pad9FA[2];
    float unk9FC;
    volatile float unkA00;
    float unkA04;
    float unkA08;
    float unkA0C;
    float unkA10;
    int unkA14;
    int padA18[26];
    GFxCharacter **stack;
    int stackCount;
    int unkA88;
    int unkA8C;
    int unkA90;
    int unkA94;
    volatile unsigned __int64 elapsedMilliseconds;
    unsigned char unkAA0;
    unsigned char unkAA1;
    unsigned char unkAA2;
    unsigned char padAA3[1];
    int unkAA4;
    int unkAA8;
    int unkAAC;
    int unkAB0;
    unsigned char unkAB4;
    unsigned char unkAB5;
    unsigned char padAB6[2];
    int unkAB8;
    int unkABC;
    int unkAC0;
    int unkAC4;
    int unkAC8;
    int unkACC;
    short unkAD0;
    unsigned char padAD2[18];
    unsigned char unkAE4;
    unsigned char unkAE5;
    unsigned char unkAE6;
    unsigned char unkAE7;
    unsigned char unkAE8;
    unsigned char unkAE9;
    unsigned char padAEA[2];
    int unkAEC;
    int padAF0[9];
    int unkB14;
    int unkB18;
    __forceinline unsigned char InitActionHead()
    {
        volatile int *head = (volatile int *)((char *)this + 0x2c);
        head[0] = (int)head;
        head[1] = (int)head;
        return 0;
    }
    GFxMovieRoot() throw();
    virtual ~GFxMovieRoot() throw();
    virtual GFxSharedState *GetSharedImpl();
};
// Initializes the movie state, focus entries, owned state providers and timing
// values. Volatile members and compiler barriers preserve the observed
// initialization order.
// FUNCTION: 0x0095AB60
GFxMovieRoot::GFxMovieRoot() throw() : list(0), count(0), unk20(0), unk28(0), unk34(InitActionHead())
{
    float one = 1.0f;

    viewport.Reset();
    _ReadWriteBarrier();
    unk6C = one;
    ((GMatrix2D *)((char *)this + 0xa8))->SetIdentity();
    _ReadWriteBarrier();
    unkC0 = 0;
    _ReadWriteBarrier();
    unkC8 = 0;
    _ReadWriteBarrier();
    unkCC = 0;
    _ReadWriteBarrier();
    unkD0 = 0;
    _ReadWriteBarrier();
    unkD4 = 0;
    _ReadWriteBarrier();
    unkD8 = 0;
    _ReadWriteBarrier();
    unkDC = 0;
    _ReadWriteBarrier();
    unkE0 = 0;
    FUN_0094F0F0((int *)((char *)this + 0xf8));
    _ReadWriteBarrier();
    unk8F6 = 0;
    _ReadWriteBarrier();
    unk8F5 = 0;
    _ReadWriteBarrier();
    unk8F4 = 0;
    _ReadWriteBarrier();
    unk8F7 = 255;
    _ReadWriteBarrier();
    char *cursor = (char *)this + 0x8f8;
    _ReadWriteBarrier();
    int remaining = 3;
    _ReadWriteBarrier();
    do
    {
        FUN_00951670(cursor);
        _ReadWriteBarrier();
        cursor += 0x30;
        _ReadWriteBarrier();
    } while (--remaining >= 0);
    _ReadWriteBarrier();
    unk9B8 = 1;
    unk9BC = 0;
    unk9C0 = 1;
    unk9D0 = 0;
    unk9D4 = 0;
    unk9DC = 0;
    unk9F4 = 0;
    unk9F8 = 0;
    unk9F9 = 0;
    unkA00 = 0;
    unk9FC = 0;
    unkA08 = 0;
    unkA14 = 0;
    unkA04 = 0;
    unkA10 = 0;
    unkA0C = 0;
    ((StateBlock *)((char *)this + 0xa18))->StateBlock::StateBlock();
    _ReadWriteBarrier();
    stack = 0;
    _ReadWriteBarrier();
    stackCount = 0;
    _ReadWriteBarrier();
    unkA88 = 0;
    _ReadWriteBarrier();
    unkA8C = 0;
    _ReadWriteBarrier();
    unkA90 = 0;
    _ReadWriteBarrier();
    unkA94 = 0;
    _ReadWriteBarrier();
    unkAA0 = 0;
    _ReadWriteBarrier();
    unkAA1 = 0;
    _ReadWriteBarrier();
    unkAA2 = 0;
    _ReadWriteBarrier();
    unkAA4 = 0;
    _ReadWriteBarrier();
    unkAA8 = 0;
    _ReadWriteBarrier();
    unkAAC = 0;
    _ReadWriteBarrier();
    unkAB8 = 0;
    _ReadWriteBarrier();
    unkABC = 0;
    _ReadWriteBarrier();
    unkAC0 = 0;
    _ReadWriteBarrier();
    unkAC4 = 0;
    _ReadWriteBarrier();
    unkAC8 = 0;
    _ReadWriteBarrier();
    unkACC = 0;
    _ReadWriteBarrier();
    unkAE4 = 0;
    _ReadWriteBarrier();
    unkAE5 = 0;
    _ReadWriteBarrier();
    unkAE6 = 0;
    _ReadWriteBarrier();
    unkAE7 = 0;
    _ReadWriteBarrier();
    unkAE8 = 0;
    unkAE9 = 1;
    FUN_0094D2C0((void **)((char *)this + 0xaf0));
    unkEC = 0;
    unkF0 = 0;
    unkB14 = 0;
    unkB18 = 0;
    unkF4 = 0.0833333358168602f;
    void *p = GMemory::Alloc(0x38);
    if (p)
    {
        static_cast<AllocationHeader *>(p)->Initialize();
        p = ::new (p) GFxSharedStateImpl(0);
    }
    else
        p = 0;
    release((void *)unkC0);
    unkC0 = (GFxSharedStateImpl *)p;
    _ReadWriteBarrier();
    unk9C4 = 0;
    p = GMemory::Alloc(0x688);
    if (p)
    {
        static_cast<AllocationHeader *>(p)->Initialize();
        p = ::new (p) GFxKeyboardState;
    }
    else
        p = 0;
    release((void *)unk9D0);
    unk9D0 = (GFxKeyboardState *)p;
    p = GMemory::Alloc(0x29c);
    if (p)
    {
        static_cast<AllocationHeader *>(p)->Initialize();
        p = ((MovieRootVisitor *)p)->FUN_0093BF20(this);
    }
    else
        p = 0;
    release((void *)unk9D4);
    unk9D4 = (MovieRootVisitor *)p;
    p = GMemory::Alloc(0x1c);
    if (p)
    {
        MovieRootVisitor *ctx = unk9D4;
        int *q = (int *)p;
        q[0] = 0;
        q[1] = 0;
        q[2] = 0;
        q[3] = 0;
        q[4] = 0;
        q[5] = *(int *)((char *)ctx + 0x10);
        ++*(int *)(q[5] + 0xc);
        q[6] = 0;
    }
    else
        p = 0;
    unk9D8 = (int)p;
    p = GMemory::Alloc(0x28);
    if (p)
    {
        static_cast<AllocationHeader *>(p)->Initialize();
        GFxSharedState *state = unkC0;
        ::new (p) GFxFontManagerStates(state);
    }
    else
        p = 0;
    release((void *)unkD8);
    unkD8 = (GFxFontManagerStates *)p;
    unk70 = 1;
    unk74 = 1;
    unk9F0 = 0;
    unkE4 = 0;
    unkE5 = 0;
    unkE7 = 0;
    unkE6 = 0;
    unk7C = 0;
    unk78 = 0;
    unk9C8 = 1;
    unk24 = 0;
    unkE8 = 0;
    unk9C9 = 0;
    unkC4 = 0;
    unk34 = 0;
    unk80 = 1;
    unk84 = 0;
    unkAB4 = 0;
    unkAB5 = 0;
    unkAD0 = 0;
    unkAB0 = 0;
    unkAEC = 0;
    unk9CA = 0;
    unk9CB = 0;
    unk9CC = 0;
    elapsedMilliseconds = FUN_0041A9D0() / 1000;
    unk98 = 0;
    unk9C = 0;
    float zero = 0.0f;
    float sum = zero + zero;
    unkA0 = sum;
    unkA4 = sum;
    unk9EC = 0;
}
