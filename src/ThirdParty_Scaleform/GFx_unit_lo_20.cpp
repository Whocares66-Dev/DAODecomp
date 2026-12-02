#include <intrin.h>
#include <stdarg.h>
#include <string.h>

#pragma intrinsic(_ReadWriteBarrier)

struct GASValue
{
    unsigned char type;
    unsigned char unk1, unk2, unk3;
    int data, unk8, unkC;

    GASValue *FUN_00982A50(const GASValue *);
    void FUN_00983480(const GASValue *);
    void FUN_00983360();
};

struct State
{
    GASValue *current;
    GASValue *start;
    GASValue *end;
    GASValue *previous;
    GASValue **blocks;
    int count;
};

struct RefObj
{
    int unk0, unk4, unk8;
    int refs;
    void FUN_009802B0();
};

struct ItemHandle
{
    RefObj *obj;
};

struct GASEnvironment
{
    int unk0, unk4;
    State state;

    ItemHandle *FUN_0092A6A0(ItemHandle *, const char *);
    ItemHandle *FUN_0092FD10(ItemHandle *, const wchar_t *);
    void FUN_00936F20(unsigned char *);
    void FUN_00936F50(const double *);
    void FUN_00936F80(ItemHandle *);
};

class GASObjectInterface;

void __fastcall FUN_00925520(State *);
void __fastcall FUN_00926290(State *);
void __cdecl FUN_009333D0(GASEnvironment *, const char *, ...);
bool __cdecl FUN_00934040(GASValue *, GASValue *, GASObjectInterface *, GASEnvironment *, int, int, const char *);

__forceinline int Top(State *stack)
{
    return (stack->current - stack->start) + (stack->count - 1) * 32;
}

__forceinline GASValue *At(State *stack, unsigned index)
{
    GASValue *entry = 0;
    if (index <= (unsigned)Top(stack))
        entry = stack->blocks[index >> 5] + (index & 31);
    return entry;
}

struct PopArguments
{
    State *stack;
    unsigned count;

    __forceinline ~PopArguments() throw()
    {
        for (; count > 0; --count)
        {
            if (stack->current->type >= 5)
                stack->current->FUN_00983360();
            --stack->current;
            if (stack->current < stack->start)
                FUN_00926290(stack);
        }
    }
};

// Parses invocation arguments, reverses them on the stack, invokes the target,
// and pops them.
// From src/ThirdParty_Scaleform/0x009376C0_FUN_009376C0.cpp
// FUNCTION: 0x009376C0
bool InvokeParsed(GASValue *value, GASValue *result, GASObjectInterface *object, GASEnvironment *env,
                  const char *format, va_list args, const char *name)
{
    GASValue temporary;
    double number;
    unsigned count = 0;
    State *stack;

    if (format)
    {
        stack = &env->state;
        const unsigned base = (stack->current - stack->start) + stack->count * 32 - 32;
        const char *cursor = format;
        char c = *cursor++;
        while (c)
        {
            if (c == '%')
            {
                c = *cursor++;
                if (c == 'd')
                {
                    ++stack->current;
                    args += sizeof(int);
                    if (stack->current >= stack->end)
                        FUN_00925520(stack);
                    GASValue *slot = stack->current;
                    if (slot)
                    {
                        int integer = *(const int *)(args - sizeof(int));
                        slot->type = 4;
                        slot->data = integer;
                    }
                }
                else if (c == 'u')
                {
                    ++stack->current;
                    temporary.type = 0;
                    if (stack->current >= stack->end)
                        FUN_00925520(stack);
                    if (stack->current)
                        stack->current->FUN_00982A50(&temporary);
                    if (temporary.type >= 5)
                        temporary.FUN_00983360();
                }
                else if (c == 'n')
                {
                    ++stack->current;
                    if (stack->current >= stack->end)
                        FUN_00925520(stack);
                    if (stack->current)
                        stack->current->type = 1;
                }
                else if (c == 'b')
                {
                    unsigned char boolean = va_arg(args, int) != 0;
                    env->FUN_00936F20(&boolean);
                }
                else if (c == 'f')
                {
                    number = va_arg(args, double);
                    env->FUN_00936F50(&number);
                }
                else if (c == 'h')
                {
                    c = *cursor++;
                    if (c == 'f')
                    {
                        number = va_arg(args, double);
                        env->FUN_00936F50(&number);
                    }
                    else
                    {
                        FUN_009333D0(env, "Error: InvokeParsed('%s','%s') - invalid format '%%h%c'\n", name, format, c);
                    }
                }
                else if (c == 's')
                {
                    ItemHandle item;
                    env->FUN_00936F80(env->FUN_0092A6A0(&item, va_arg(args, const char *)));
                    RefObj *ref = item.obj;
                    if (--ref->refs == 0)
                        ref->FUN_009802B0();
                }
                else if (c == 'l')
                {
                    c = *cursor++;
                    if (c == 's')
                    {
                        ItemHandle item;
                        env->FUN_00936F80(env->FUN_0092FD10(&item, va_arg(args, const wchar_t *)));
                        RefObj *ref = item.obj;
                        if (--ref->refs == 0)
                            ref->FUN_009802B0();
                    }
                    else
                    {
                        FUN_009333D0(env, "Error: InvokeParsed('%s','%s') - invalid format '%%l%c'\n", name, format, c);
                    }
                }
                else
                {
                    FUN_009333D0(env, "Error: InvokeParsed('%s','%s') - invalid format '%%%c'\n", name, format, c);
                }
            }
            else
            {
                FUN_009333D0(env, "Error: InvokeParsed('%s','%s') - invalid char '%c'\n", name, format, c);
            }
            while (*cursor && (*cursor == ' ' || *cursor == '\t' || *cursor == ','))
                ++cursor;
            c = *cursor++;
        }

        count = (stack->current - stack->start) + stack->count * 32 - base - 32;
        int pairs = (int)count >> 1;
        unsigned low = 0, high = count;
        for (int i = 0; i < pairs; ++i, ++low, --high)
        {
            GASValue *last = At(stack, base + high);
            _ReadWriteBarrier();
            GASValue *first = At(stack, base + low + 1);
            temporary.FUN_00982A50(first);
            first->FUN_00983480(last);
            last->FUN_00983480(&temporary);
            if (temporary.type >= 5)
                temporary.FUN_00983360();
        }
    }

    stack = &env->state;
    int top = (stack->current - stack->start) + stack->count * 32 - 32;
    bool invoked = FUN_00934040(value, result, object, env, count, top, name);
    PopArguments pop = {stack, count};
    return invoked;
}

namespace GMemory
{
void __stdcall Free(void *);
}
struct Ref
{
    int count;
    char unk4;
};
__forceinline void Release(Ref *p)
{
    if (p && --p->count == 0)
        GMemory::Free(p);
}
struct Object;
struct Ops
{
    void(__thiscall *first)(Object *);
    void(__fastcall *second)(Object *, int);
};
struct Object
{
    void **vtable;
    int unk4;
    Ops *unk8;
    char padC[0x18];
    Object *unk24;
    Object *FUN_009AE890(void *, Object *, Object *, int);
};
struct Provider
{
    void **vtable;
};
struct Context
{
    char pad0[0x10];
    Provider provider;
    char pad14[0xaa0];
    bool unkAB4;
    char padAB5[0xf];
    Ref *unkAC4;
    Object *unkAC8;
    int unkACC;
    short unkAD0;
    void FUN_009534E0(Object *);
    void FUN_009535A0(Object *);
};

namespace GMemory
{
void __stdcall Free(void *);
}
typedef struct
{
    void FUN_00956050();
} Item;
typedef struct
{
    char pad[0xaa4];
    Item **items;
    unsigned count;
    unsigned flags;
} Data;

namespace GMemory
{
void __stdcall Free(void *);
}
struct Entry;
struct Array
{
    Entry **unk0;
    int unk4;
    void FUN_0098C1B0(int);
};
struct Buffer
{
    void *unk0;
    void FUN_00986B80(int);
};
struct Handler
{
    int unk0;
    int unk4;
    void (**unk8)();
};
struct Entry
{
    int unk0[3];
    Handler *unkC;
    Buffer unk10;
};
