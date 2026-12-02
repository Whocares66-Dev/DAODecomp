#include "gfx/GArray.h"
#include "gfx/GMemory.h"
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)

struct Entry
{
    unsigned type;
    unsigned unk4;
    unsigned unk8;
    Entry() : type(11), unk4(0), unk8(0)
    {
    }
};

// Resizes a 12-byte element array and initializes new tokens.
// From src/ThirdParty_Scaleform/0x009A9BA0_FUN_009A9BA0.cpp
// FUNCTION: 0x009A9BA0 GArrayDataBase<Entry>::Resize
template void GArrayDataBase<Entry>::Resize(UPInt);

#include <string.h>
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

struct Context;

template <class T> class GRefCountBase
{
  public:
    virtual ~GRefCountBase();
    int unk4[3];
};

class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface
{
  public:
    void FUN_009ADF20(Context *, bool);
};

struct Value
{
    unsigned char type;
    char pad1[3];
    unsigned char data;
    char pad5[11];

    __forceinline Value(unsigned char value) : type(2), data(value)
    {
    }
    void FUN_00983360();
};

struct State
{
    Value *cur;
    Value *base;
    Value *end;
    Value *previous;
    Value **blocks;
    unsigned blockCount;
};

struct RefObj
{
    char pad0[12];
    int refs;
    void FUN_009802B0();

    __forceinline void Release()
    {
        if (--refs == 0)
            FUN_009802B0();
    }
};

struct Table
{
    RefObj *FUN_00980310(const char *, int, unsigned);
};

struct StringManager
{
    char pad0[0x22c];
    Table table;
};

struct GlobalContext
{
    char pad0[0x10];
    StringManager manager;
};

struct Context
{
    char pad0[8];
    State stack;
    char pad20[0x58];
    GlobalContext *global;
};

struct Name
{
    RefObj *ref;

    __forceinline Name(GlobalContext *context, const char *key)
        : ref(context->manager.table.FUN_00980310(key, strlen(key), 0))
    {
        ++ref->refs;
    }

    __forceinline ~Name() throw()
    {
        ref->Release();
    }
};

void __fastcall FUN_00925520(State *);
void __fastcall FUN_00926290(State *);
void __cdecl FUN_009A44B0(Context *, GASObjectInterface *, const Name &, int, int) throw();

// Pushes the load-success flag, broadcasts onLoad with that argument, then pops
// it.
// From src/ThirdParty_Scaleform/0x009ADF20_FUN_009ADF20.cpp
// FUNCTION: 0x009ADF20
void GASObject::FUN_009ADF20(Context *ctx, bool success)
{
    State *stack = &ctx->stack;
    ++stack->cur;
    if (stack->cur >= stack->end)
        FUN_00925520(stack);

    Value *slot = stack->cur;
    if (slot)
        slot->Value::Value(success);

    GASObjectInterface *object = this;
    int index = stack->cur - stack->base + stack->blockCount * 32 - 32;
    FUN_009A44B0(ctx, object, Name(ctx->global, "onLoad"), 1, index);

    if (stack->cur->type >= 5)
        stack->cur->FUN_00983360();
    --stack->cur;
    if (stack->cur < stack->base)
        FUN_00926290(stack);
}
