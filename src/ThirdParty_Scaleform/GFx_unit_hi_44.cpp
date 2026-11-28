#include <new>
#include "GASEnvironment.h" // verified class header (tools/adopt.py)
struct RefObj
{
    const char *text;
    int u4, u8, refs, u10, length;
    void FUN_009802B0();
};
struct GASEnvironment;
struct GASValue;
struct ExternalValue
{
    int type;
    int rest[3];
    ExternalValue() : type(0)
    {
    }
};
struct Buffer
{
    int pad[6];
    unsigned count;
};
struct Handler
{
    virtual void unk0();
    virtual void Call(void *, const char *, ExternalValue *, unsigned);
};
struct FUN_00954910_Object
{
    char pad[0xd4];
    Handler *handler;
    char pad2[0x900];
    Buffer *buffer;
    Value result;
    void FUN_00954910(GASEnvironment *, const GASValue *, ExternalValue *);
};
struct GASValue
{
    RefObj **FUN_00983980(RefObj **, GASEnvironment *, int) const;
};
struct EnvHolder
{
    char pad[0x10];
    RefObj *str;
};
struct CallState
{
    int pad;
    Value *result;
    char pad8[0x10];
    GASEnvironment *env;
    int count;
    GASValue *FUN_00983430(unsigned);
};
void *__stdcall FUN_00419220(unsigned);
FUN_00954910_Object *__fastcall FUN_00930D10(GASEnvironment *);

// Declares the copy operation absent from the verified Value header.
struct ValueCopy : Value
{
    void FUN_00983480(const Value *);
};
void __cdecl FUN_009CB460(CallState *, const char *, ...);
__forceinline void Release(RefObj *p)
{
    if (--p->refs == 0)
        p->FUN_009802B0();
}
// Invokes the external interface handler with converted arguments.
// From src/ThirdParty_Scaleform/0x009CB5F0_FUN_009CB5F0.cpp
// FUNCTION: 0x009CB5F0
void FUN_009CB5F0(CallState *state)
{
    FUN_00954910_Object *object = FUN_00930D10(state->env);
    if (object->handler)
    {
        RefObj *name = ((EnvHolder *)state->env->unk78)->str;
        ++name->refs;
        unsigned count = 0;
        if (state->count >= 1)
        {
            RefObj *tmp;
            RefObj *next = *state->FUN_00983430(0)->FUN_00983980(&tmp, state->env, -1);
            ++next->refs;
            Release(name);
            name = next;
            Release(tmp);
            count = state->count - 1;
        }
        struct Storage
        {
            int data[40];
        } local;
        ExternalValue *args = count > 10 ? (ExternalValue *)FUN_00419220(count * 16) : (ExternalValue *)&local;
        object->buffer->count = 0;
        for (unsigned i = 0; i < count; ++i)
        {
            GASValue *value = state->FUN_00983430(i + 1);
            ExternalValue *out = new (args + i) ExternalValue;
            object->FUN_00954910(state->env, value, out);
        }
        object->result.FUN_00983360();
        *(char *)&object->result = 0;
        const char *text;
        if (name->length == 0)
            text = 0;
        else
            text = name->text;
        object->handler->Call(object, text, args, count);
        ((ValueCopy *)state->result)->FUN_00983480(&object->result);
        if (count > 40)
            GMemory::Free(args);
        Release(name);
    }
    else
    {
        FUN_009CB460(state, "Warning: ExternalInterface.call - handler is not installed.\n");
        Value *result = state->result;
        result->FUN_00983360();
        *(char *)result = 0;
    }
}

#include <intrin.h>
// Initializes the 33-word data block.
// From src/ThirdParty_Scaleform/0x009EB170_FUN_009EB170.cpp
// FUNCTION: 0x009EB170
unsigned int *__fastcall FUN_009EB170(unsigned int *self)
{
    unsigned int *p = self;
    unsigned int zero = (unsigned int)((char *)self - (char *)self);
    unsigned int forty = 0x40;
    p[0] = zero;
    p[1] = zero;
    p[2] = zero;
    p[3] = zero;
    _ReadWriteBarrier();
    p[4] = forty;
    p[5] = zero;
    p[6] = zero;
    p[7] = zero;
    p[8] = zero;
    p[9] = forty;
    p[10] = zero;
    p[11] = zero;
    p[12] = zero;
    p[13] = zero;
    p[14] = forty;
    p[15] = zero;
    p[16] = zero;
    p[17] = zero;
    p[18] = zero;
    p[19] = zero;
    p[20] = zero;
    p[21] = zero;
    p[22] = forty;
    p[23] = zero;
    p[24] = zero;
    p[25] = zero;
    p[26] = zero;
    p[27] = forty;
    p[28] = zero;
    p[29] = zero;
    p[30] = zero;
    p[31] = zero;
    p[32] = forty;
    return self;
}
