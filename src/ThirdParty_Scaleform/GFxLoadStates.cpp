#include "GFxLoadStates.h"
#include <new>
#include "GRefCountBaseImpl.h"
#include "GFxMovieDefBindStates.h"

struct GFxLoadStatesObj
{
    int *Get(unsigned char flags);
};

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

int **__fastcall FUN_0090F280(int **);

struct GFxLoadStatesRefOps
{
    void(__thiscall *add)(GRefCountBaseImpl *);
    void(__fastcall *release)(GRefCountBaseImpl *, int);
};

#define RELEASE(p)                                                                                                     \
    if (p)                                                                                                             \
    ((GFxLoadStatesRefOps *)(p)->GRefCountBaseImpl::pRefCountImpl)->release((p), 0)

#define ADD(p)                                                                                                         \
    if (p)                                                                                                             \
    ((GFxLoadStatesRefOps *)(p)->GRefCountBaseImpl::pRefCountImpl)->add(p)

#define GET(field, id)                                                                                                 \
    {                                                                                                                  \
        GRefCountBaseImpl *p = bag->GetStateAddRef((GFxState::StateType)(id));                                         \
        ADD(p);                                                                                                        \
        RELEASE(field);                                                                                                \
        (field) = p;                                                                                                   \
        RELEASE(p);                                                                                                    \
    }

struct GRefCountBaseImplVtable
{
    void(__thiscall *add)(GRefCountBaseImpl *);
    void(__fastcall *release)(GRefCountBaseImpl *, int);
};

#define OPS(p) ((GRefCountBaseImplVtable *)(p)->GRefCountBaseImpl::pRefCountImpl)

#define COPY_FIELD(x)                                                                                                  \
    {                                                                                                                  \
        GRefCountBaseImpl *p = source->x.p;                                                                            \
        if (p)                                                                                                         \
            OPS(p)->add(p);                                                                                            \
        if (result->x.p)                                                                                               \
            OPS(result->x.p)->release(result->x.p, 0);                                                                 \
        result->x.p = source->x.p;                                                                                     \
    }

// From src/ThirdParty_Scaleform/0x0091DCC0_FUN_0091DCC0.cpp
// FUNCTION: 0x0091DCC0
int *GFxLoadStatesObj::Get(unsigned char flags)
{
    int *result = 0;
    if ((flags & 0x80) == 0)
    {
        int *p = *(int **)((char *)this + 0x10);
        p = *(int **)((char *)p + 0x18);
        if (p != 0 && *(unsigned char *)((char *)p + 0x14) == 0)
            result = p;
    }
    return result;
}

// FUNCTION: 0x0091F160
GFxLoadStates::GFxLoadStates() throw()
{
    _ReadWriteBarrier();
    *(void *volatile *)&unk10.p = 0;
    *(void *volatile *)&pLog.p = 0;
    *(void *volatile *)&unk18.p = 0;
    *(void *volatile *)&unk1C.p = 0;
    *(void *volatile *)&unk20.p = 0;
    *(void *volatile *)&unk24.p = 0;
    *(void *volatile *)&unk28.p = 0;
    *(void *volatile *)&unk2C.p = 0;
    *(void *volatile *)&unk30.p = 0;
    *(void *volatile *)&unk34.p = 0;
    *(void *volatile *)&unk38.p = 0;
    FUN_0090F280((int **)((char *)&unk40.p + (unk3C.p = 0, 0)));
    unk44 = 0;
    _ReadWriteBarrier();
    arr.p = 0;
    arr.count = 0;
    arr.capacity = 0;
    SetRefCountMode(1);
}

// From src/ThirdParty_Scaleform/0x0091F1C0_FUN_0091F1C0.cpp
// FUNCTION: 0x0091F1C0
GFxLoadStates::GFxLoadStates(GFxLoaderImpl *loader, GFxSharedState *bag, GFxMovieDefBindStates *bind) throw()
{
    _ReadWriteBarrier();
    *(GRefCountBaseImpl *volatile *)&unk10.p = 0;
    *(GFxLog *volatile *)&pLog.p = 0;
    *(GRefCountBaseImpl *volatile *)&unk18.p = 0;
    *(GRefCountBaseImpl *volatile *)&unk1C.p = 0;
    *(GRefCountBaseImpl *volatile *)&unk20.p = 0;
    *(GRefCountBaseImpl *volatile *)&unk24.p = 0;
    *(GRefCountBaseImpl *volatile *)&unk28.p = 0;
    *(GRefCountBaseImpl *volatile *)&unk2C.p = 0;
    *(GRefCountBaseImpl *volatile *)&unk30.p = 0;
    *(GRefCountBaseImpl *volatile *)&unk34.p = 0;
    *(GRefCountBaseImpl *volatile *)&unk38.p = 0;
    FUN_0090F280((int **)((char *)&unk40.p + (unk3C.p = 0, 0)));
    unk44 = 0;
    _ReadWriteBarrier();
    arr.p = 0;
    arr.count = 0;
    arr.capacity = 0;
    SetRefCountMode(1);
    ADD(loader);
    RELEASE(unk3C.p);
    unk3C.p = loader;
    GRefCountBaseImpl *p = loader->unk20.p;
    ADD(p);
    RELEASE(unk38.p);
    unk38.p = p;
    if (!bag)
        bag = loader;
    GFxMovieDefBindStates *b;
    if (bind)
        b = new GFxMovieDefBindStates(*bind);
    else
        b = new GFxMovieDefBindStates((void *)bag);
    RELEASE(unk10.p);
    unk10.p = b;
    {
        GFxState *p = bag->GetStateAddRef(GFxState::State_Log);
        ADD(p);
        RELEASE(pLog.p);
        pLog.p = static_cast<GFxLog *>(p);
        RELEASE(p);
    }
    GET(unk18.p, 13);
    GET(unk1C.p, 14);
    GET(unk24.p, 17);
    GET(unk20.p, 22);
    GET(unk28.p, 1);
    GET(unk2C.p, 28);
    GET(unk30.p, 29);
    GET(unk34.p, 31);
}

// From src/ThirdParty_Scaleform/0x0091F500_FUN_0091F500.cpp
// FUNCTION: 0x0091F500
GFxLoadStates::~GFxLoadStates() throw()
{
}

// Copies the load states while cloning the bind states.
// FUNCTION: 0x0091F620
GFxLoadStates *__fastcall FUN_0091F620(GFxLoadStates *source)
{
    void *a = GMemory::Alloc(sizeof(GFxMovieDefBindStates));
    GFxMovieDefBindStates *bind;
    if (a)
    {
        ((GRefCountBaseImpl *)a)->RefCount = GFC_REFCOUNT_KEY1;
        ((GRefCountBaseImpl *)a)->pRefCountImpl = (GRefCountImpl *)UPInt(GFC_REFCOUNT_KEY2);
        bind = ::new (a) GFxMovieDefBindStates(*source->unk10.p);
    }
    else
        bind = 0;
    void *b = GMemory::Alloc(sizeof(GFxLoadStates));
    GFxLoadStates *result;
    if (b)
    {
        ((GRefCountBaseImpl *)b)->RefCount = GFC_REFCOUNT_KEY1;
        ((GRefCountBaseImpl *)b)->pRefCountImpl = (GRefCountImpl *)UPInt(GFC_REFCOUNT_KEY2);
        result = ::new (b) GFxLoadStates;
    }
    else
        result = 0;
    if (result)
    {
        if (bind)
        {
            GRefCountBaseImplVtable *ops = OPS(bind);
            _ReadWriteBarrier();
            ops->add(bind);
        }
        if (result->unk10.p)
            OPS(result->unk10.p)->release(result->unk10.p, 0);
        result->unk10.p = bind;
        COPY_FIELD(unk3C);
        COPY_FIELD(pLog);
        COPY_FIELD(unk1C);
        COPY_FIELD(unk20);
        COPY_FIELD(unk24);
        COPY_FIELD(unk18);
        COPY_FIELD(unk38);
        COPY_FIELD(unk2C);
        COPY_FIELD(unk30);
        COPY_FIELD(unk34);
        COPY_FIELD(unk28);
    }
    if (bind)
        OPS(bind)->release(bind, 0);
    return result;
}
