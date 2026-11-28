#include "gfx/GMemory.h"
struct RefThing;
struct RefThingCtor;
struct GASEnvironment;
struct Object;
struct Dispatch
{
    void(__thiscall *addref)(Object *);
    void(__fastcall *release)(Object *, int);
};
struct Interface;
struct InterfaceVtable
{
    void *a;
    void *b;
    int(__thiscall *type)(Interface *);
};
struct Interface
{
    InterfaceVtable *vtable;
};
struct Object
{
    int unk0, unk4;
    Dispatch *unk8;
    int unkC;
    Interface iface;
};
struct GASValue
{
    void FUN_00984200(Object *);
};
struct ScaleformContext
{
    RefThing *FUN_00935650(RefThingCtor *);
};
struct State
{
    int unk0;
    GASValue *unk4;
    Interface *unk8;
    int pad[3];
    ScaleformContext *unk18;
    int unk1C;
    char *FUN_00983430(unsigned);
};
char *__fastcall FUN_00983430(State *, void *, unsigned);
struct RefHolder
{
    void FUN_009B9E50(RefThing *);
};
struct GASColorObject
{
    char pad[0x38];
    GASColorObject(GASEnvironment *, RefThing *) throw();
    static __forceinline void *operator new(unsigned n) throw()
    {
        void *p = GMemory::Alloc(n);
        if (p)
        {
            ((unsigned *)p)[1] = 0x56471e89;
            ((unsigned *)p)[2] = 0x9fe1234a;
        }
        return p;
    }
};
// Creates or updates a color object and assigns it to the result value.
// FUNCTION: 0x009BA730
void FUN_009BA730(State *state)
{
    RefThing *ref = 0;
    if (state->unk1C >= 1)
        ref = state->unk18->FUN_00935650(
            (RefThingCtor *)((char *(__thiscall *)(State *, unsigned))FUN_00983430)(state, 0));
    Object *obj;
    if (state->unk8 && state->unk8->vtable->type(state->unk8) == 0x15)
    {
        Object *x = state->unk8 ? (Object *)((char *)state->unk8 - 0x10) : 0;
        if (x)
            x->unk8->addref(x);
        ((RefHolder *)x)->FUN_009B9E50(ref);
        obj = x;
    }
    else
    {
        GASColorObject *color = new GASColorObject((GASEnvironment *)state->unk18, ref);
        obj = (Object *)color;
    }
    state->unk4->FUN_00984200(obj);
    if (obj)
        obj->unk8->release(obj, 0);
}
