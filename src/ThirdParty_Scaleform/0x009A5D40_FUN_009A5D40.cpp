#include <intrin.h>
struct RefObj
{
    char pad0[12];
    int refs;
    void FUN_009802B0();
};
struct Object;
struct GASValue
{
    char unk0;
    void FUN_00983360();
    void FUN_00984200(Object *);
};
struct State
{
    char pad0[4];
    GASValue *value;
    char pad8[16];
    void *unk18;
    int unk1C;
    char *FUN_00983430(unsigned);
};
struct Object
{
    char pad0[8];
    void(__fastcall **unk8)(Object *, int);
};

struct Result
{
    void FUN_00983980(RefObj **, void *, int);
};
Object *FUN_009A5920(void *, RefObj **);
// Initializes a value and processes the first available entry.
// FUNCTION: 0x009A5D40
void FUN_009A5D40(State *state)
{
    GASValue *value = state->value;
    value->FUN_00983360();
    value->unk0 = 1;
    if (state->unk1C >= 1)
    {
        RefObj *ref;
        ((Result *)state->FUN_00983430(0))->FUN_00983980(&ref, state->unk18, -1);
        Object *obj = FUN_009A5920(state->unk18, &ref);
        if (obj)
        {
            state->value->FUN_00984200(obj);
            obj->unk8[1](obj, 0);
        }
        RefObj *r = ref;
        --r->refs;
        _ReadWriteBarrier();
        if (r->refs == 0)
            r->FUN_009802B0();
    }
}
