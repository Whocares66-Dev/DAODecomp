#include <intrin.h>
#include <string.h>
namespace GMemory
{
void __stdcall Free(void *);
}
struct EntryData
{
    int refs;
    char active;
};
struct Entry
{
    EntryData *data;
    int value;
};
struct Array
{
    Entry *entries;
    int size;
    void FUN_00924580(int);
};
struct State
{
    char pad[0x67c];
    Array array;
};
// Removes inactive entries from the array.
// From src/ThirdParty_Scaleform/0x009B3F90_FUN_009B3F90.cpp
// FUNCTION: 0x009B3F90
void __fastcall FUN_009B3F90(State *state)
{
    int count = state->array.size;
    for (int i = count - 1; i >= 0; --i)
    {
        Array *a = &state->array;
        Entry *e = &a->entries[i];
        if (e->value)
        {
            if (!e->data->active)
            {
                EntryData *p = e->data;
                if (p && --p->refs == 0)
                    GMemory::Free(p);
                e->data = 0;
                e->value = 0;
            }
        }
        if (!e->value)
        {
            if (a->size == 1)
                a->FUN_00924580(0);
            else
            {
                Entry *current = a->entries + i;
                _ReadWriteBarrier();
                EntryData *p = current->data;
                if (p && --p->refs == 0)
                    GMemory::Free(p);
                int n = a->size - i - 1;
                Entry *dest = a->entries + i;
                memmove(dest, dest + 1, n * sizeof(Entry));
                --a->size;
            }
        }
    }
}

struct Value
{
    unsigned char type;
    int data[3];
    double FUN_00983A20(void *);
    void FUN_00983360();
};
struct Object
{
    char pad[0x78];
    char *unk78;
};
struct Interface;
struct VTable
{
    void *slots[13];
    void(__thiscall *get)(Interface *, char **, char *, Value *);
};
struct Interface
{
    VTable *vtable;
};
struct Context
{
    char pad[0x10];
    Interface iface;
};
// Reads two values and converts them to doubles.
// From src/ThirdParty_Scaleform/0x009C6A80_FUN_009C6A80.cpp
// FUNCTION: 0x009C6A80
void FUN_009C6A80(Object *obj, Context *ctx, double *out)
{
    char **field = &obj->unk78;
    Value v[2];
    v[0].type = 0;
    v[1].type = 0;
    ctx->iface.vtable->get(&ctx->iface, field, *field + 0x1d8, &v[0]);
    ctx->iface.vtable->get(&ctx->iface, field, *field + 0x1dc, &v[1]);
    double a = v[0].FUN_00983A20(obj);
    double b = v[1].FUN_00983A20(obj);
    out[0] = a;
    out[1] = b;
    Value *p = v + 2;
    int i = 1;
    do
    {
        --p;
        if (p->type >= 5)
            p->FUN_00983360();
    } while (--i >= 0);
}
