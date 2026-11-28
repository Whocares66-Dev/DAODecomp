#include "GFxMovieDefBindStates.h"

extern int DAT_00B49208[];

typedef void(__fastcall *ReleaseFn)(void *, int) throw();

typedef void(__thiscall *GetFn)(void *, void **, int *, int) throw();

__forceinline void assign(void *&dst, void *src)
{
    if (dst)
        (*(ReleaseFn **)((char *)dst + 8))[1](dst, 0);
    dst = src;
}

struct RefObject;

struct RefOps
{
    void(__thiscall *addRef)(RefObject *) throw();
    void(__fastcall *release)(RefObject *, int) throw();
};

struct RefObject
{
    int unk0, unk4;
    RefOps *ops;
};

// From src/ThirdParty_Scaleform/0x0091DAE0_FUN_0091DAE0.cpp
// FUNCTION: 0x0091DAE0
GFxMovieDefBindStates::GFxMovieDefBindStates(void *bag) throw() : p0(0), p1(0), p2(0), p3(0), p4(0), p5(0), p6(0), p7(0)
{

    SetRefCountMode(1);
    void *states[8];
    GetFn fn = (*(GetFn **)bag)[4];
    states[0] = 0;
    states[1] = 0;
    states[2] = 0;
    states[3] = 0;
    states[4] = 0;
    states[5] = 0;
    states[6] = 0;
    states[7] = 0;
    fn(bag, states, DAT_00B49208, 8);
    assign((void *&)p0, states[0]);
    assign((void *&)p1, states[1]);
    assign((void *&)p2, states[2]);
    assign((void *&)p3, states[3]);
    assign((void *&)p4, states[4]);
    assign((void *&)p5, states[5]);
    assign((void *&)p6, states[6]);
    assign((void *&)p7, states[7]);
}

// From src/ThirdParty_Scaleform/0x0091DF20_FUN_0091DF20.cpp
// FUNCTION: 0x0091DF20
GFxMovieDefBindStates::GFxMovieDefBindStates(const GFxMovieDefBindStates &other) throw()
{
    *(RefObject *volatile *)&unk10 = 0;
    *(RefObject *volatile *)&unk14 = 0;
    *(RefObject *volatile *)&unk18 = 0;
    *(RefObject *volatile *)&unk1C = 0;
    *(RefObject *volatile *)&unk20 = 0;
    *(RefObject *volatile *)&unk24 = 0;
    *(RefObject *volatile *)&unk28 = 0;
    *(RefObject *volatile *)&unk2C = 0;
    SetRefCountMode(1);
#define COPY(x)                                                                                                        \
    {                                                                                                                  \
        RefObject *p = other.x;                                                                                        \
        if (p)                                                                                                         \
            p->ops->addRef(p);                                                                                         \
    }                                                                                                                  \
    if (x)                                                                                                             \
        (x)->ops->release((x), 0);                                                                                     \
    (x) = other.x;
    COPY(unk10)
    COPY(unk14) COPY(unk18) COPY(unk1C) COPY(unk24) COPY(unk20) COPY(unk28) COPY(unk2C)
#undef COPY
}

__forceinline void ReleaseState(RefObject *p)
{
    if (p)
        p->ops->release(p, 0);
}

// The body is 0x0091DC20 (called by the deleting destructor 0x0091E090): the
// eight states, last first.
GFxMovieDefBindStates::~GFxMovieDefBindStates() throw()
{
    ReleaseState(unk2C);
    ReleaseState(unk28);
    ReleaseState(unk24);
    ReleaseState(unk20);
    ReleaseState(unk1C);
    ReleaseState(unk18);
    ReleaseState(unk14);
    ReleaseState(unk10);
}
