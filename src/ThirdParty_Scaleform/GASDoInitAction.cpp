#include "gfx/GRefCount.h"
#include "GASDoInitAction.h"

struct GStream
{
    char pad[0x15];
    char unk15;
    char pad16[0x12];
    int pos, end, unk30;
    unsigned char *data;
    void FUN_00915C40(int);
};

struct FUN_00917220
{
    unsigned char *current;
    unsigned remaining;
    void *FUN_00917640(unsigned);
};

struct ActionOwner
{
    int unk0;
    void *unk4;
};

template <class T> struct GArrayDataBase
{
    T *data;
    unsigned size, capacity;
    void Resize(unsigned);
    __forceinline void Append(T value)
    {
        unsigned n = size + 1;
        Resize(n);
        data[n - 1] = value;
    }
};

struct Loader
{
    char pad[0x1c];
    int log[3];
    struct
    {
        char pad[0x10];
        FUN_00917220 arena;
    } *context;
    int unk2C;
    GStream stream;
    char pad68[0x304 - 0x68];
    GArrayDataBase<GASDoInitAction *> actions;
    GStream *streamPtr;
};

void __cdecl FUN_009105E0(int *, const char *, int);

void __cdecl FUN_00933CF0(int *, const char *, unsigned short);

struct ReadResult
{
    unsigned value;
};

__forceinline ReadResult Read(GStream *s)
{
    s->unk15 = 0;
    if (s->end - s->pos < 2)
        s->FUN_00915C40(2);
    unsigned short id = (s->data[s->pos + 1] << 8) | s->data[s->pos];
    s->pos += 2;
    ReadResult result = {id};
    return result;
}

// From src/ThirdParty_Scaleform/0x00938050_FUN_00938050.cpp
// FUNCTION: 0x00938050
void GASDoInitAction::NoOp_4(void *p)
{
    ASContext *ctx = (ASContext *)p;
    if (unk4 && unk4->size >= 1 && *unk4->text)
    {
        GASActionBuffer *p = (GASActionBuffer *)GMemory::Alloc(0x28);
        if (p)
        {
            GRefCountBaseImpl::InitNewRefCountMem(p);
            ActionData *d = unk4;
            char *t = ctx->GetTarget();
            p = ::new ((void *)p) GASActionBuffer((GASStringContext *)(t + 0x78), (GASActionBufferData *)d);
        }
        else
            p = 0;
        ctx->FUN_00967090(p, 2);
        if (p)
            ((void(__fastcall *)(void *, int))(*(void ***)((char *)p + 8))[1])(p, 0);
    }
}

// From src/ThirdParty_Scaleform/0x00938180_FUN_00938180.cpp
// FUNCTION: 0x00938180
void __stdcall GASDoInitAction::FUN_00938180(Loader *loader, int *tag)
{
    GStream *s = loader->streamPtr ? loader->streamPtr : &loader->stream;
    unsigned short id = (unsigned short)Read(s).value;
    int *log = loader->log;
    FUN_009105E0(log, "  tag %d: DoInitActionLoader\n", *tag);
    FUN_00933CF0(log, "  -- init actions for sprite %d\n", id);
    FUN_00917220 *arena = &loader->context->arena;
    void *p;
    unsigned n = arena->remaining;
    if (n >= 8)
    {
        unsigned char *q = arena->current;
        n -= 8;
        unsigned char *next = q + 8;
        arena->current = next;
        arena->remaining = n;
        p = q;
    }
    else
        p = arena->FUN_00917640(8);
    GASDoInitAction *action;
    if (p)
    {
        action = new (p) GASDoInitAction;
    }
    else
        action = 0;
    s = loader->streamPtr ? loader->streamPtr : &loader->stream;
    action->FUN_00937ED0(s);
    loader->actions.Append(action);
}
