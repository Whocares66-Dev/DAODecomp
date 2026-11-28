#include <math.h>
struct Input;
struct State;
struct GASPointObject;
struct Value
{
    char type;
    void FUN_00983360();
    double FUN_00983A20(Input *);
};
struct Object;
struct GASValue : Value
{
    void FUN_00984200(Object *);
};
struct State
{
    int unk0;
    GASValue *result;
    char pad[16];
    Input *input;
    int count;
    Value *FUN_00983430(unsigned);
};
struct Entry
{
    char pad[32];
    float x, y;
    char pad2[8];
};
struct Target
{
    void **vtable;
    char pad[0x8f4];
    Entry entries[4];
};
Target *__fastcall FUN_00930D10(Input *);
Value *__fastcall FUN_00983430(State *, void *, unsigned);
double FUN_00920130(double);
namespace GMemory
{
void *__stdcall Alloc(unsigned);
}
struct RefTarget
{
    void *unk0;
    void(__fastcall *unk4)(GASPointObject *, int);
};
struct GASPointObject
{
    int unk0, unk4;
    union {
        RefTarget *unk8;
        unsigned signature;
    };
    char pad[36];
    static void *operator new(unsigned n) throw()
    {
        GASPointObject *p = (GASPointObject *)GMemory::Alloc(n);
        if (p)
        {
            p->unk4 = 0x56471e89;
            p->signature = 0x9fe1234a;
        }
        return p;
    }
    GASPointObject(Input *) throw();
};
struct Holder
{
    void Run(Input *, double *);
};
__forceinline void *operator new(unsigned, void *p)
{
    return p;
}
// Creates a point from a selected entry and stores it as the result.
// FUNCTION: 0x009BFA00
void FUN_009BFA00(State *state)
{

    {
        GASValue *result = state->result;
        result->FUN_00983360();
        result->type = 0;
    }
    Target *target = FUN_00930D10(state->input);
    unsigned index = 0;
    if (state->count > 0)
        index = (unsigned)state->FUN_00983430(0)->FUN_00983A20(state->input);
    if (index < ((unsigned(__thiscall *)(Target *))target->vtable[49])(target))
    {
        Entry *entry;
        if (index >= 4)
            entry = 0;
        else
            entry = &target->entries[index];
        struct
        {
            float x, y;
        } pt = {entry->x, entry->y};
        GASPointObject *obj = new GASPointObject(state->input);
        double coords[2];
        coords[0] = FUN_00920130(floor(pt.x + 0.5));
        coords[1] = FUN_00920130(floor(pt.y + 0.5));
        ((Holder *)obj)->Run(state->input, coords);
        state->result->FUN_00984200((Object *)obj);
        if (obj)
            obj->unk8->unk4(obj, 0);
    }
}
