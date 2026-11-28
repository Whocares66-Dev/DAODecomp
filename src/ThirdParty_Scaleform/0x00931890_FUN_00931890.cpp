#include "gfx/GMemory.h"
#include <windows.h>
#include <stddef.h>
unsigned long __cdecl _strtoul(char *, char **, int);
int __cdecl FUN_0090B0D0(char *, size_t, const char *, ...);
int **__fastcall FUN_0090F280(int **);
unsigned long FUN_009B3B00();
struct Value;
struct ValueVTable
{
    void *unk0;
    void(__thiscall *get)(Value *, const char *, int **);
    void(__thiscall *set)(Value *, const char *, const char *);
};
struct Value
{
    ValueVTable *vtable;
    int unk4;
    void **unk8;
    int unkC;
    int unk10;
    int unk14;
};
struct ContextVTable
{
    void *unk0;
    void *unk4;
    void *unk8;
    Value *(__thiscall *get)(void *, int);
};
struct Context
{
    char pad0[16];
    ContextVTable *vtable;
};
// Reads or initializes the random value in a context.
// FUNCTION: 0x00931890
unsigned long FUN_00931890(Context *context)
{
    char buf[64];
    Value *value = context->vtable->get(&context->vtable, 32);
    if (value)
    {
        ((void(__fastcall *)(Value *, int))value->unk8[1])(value, 0);
        if (!value->unk14)
        {
            unsigned long result = FUN_009B3B00();
            FUN_0090B0D0(buf, 64, "%d", result);
            value->vtable->set(value, "random", buf);
            return result;
        }
        int *str;
        FUN_0090F280(&str);
        value->vtable->get(value, "random", &str);
        unsigned long result = _strtoul((char *)str + 12, 0, 10);
        int *ptr = str;
        LONG refs = InterlockedExchangeAdd((LONG *)ptr + 2, -1) - 1;
        if (refs)
            return result;
        GMemory::Free(ptr);
        return result;
    }
    return FUN_009B3B00();
}
