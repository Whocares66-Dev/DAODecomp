namespace GMemory
{
void __stdcall Free(void *ptr);
}

struct Item;
struct ItemOps
{
    void(__thiscall *f0)(Item *);
    void(__fastcall *f1)(Item *, int);
};
struct Item
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Dispatch(int a, int b, int c);
    int unk4;
    ItemOps *ops;
};
struct Ref
{
    int refs;
    char flag;
};
struct Entry
{
    Ref *ref;
    Item *obj;
};

struct Holder
{
    char pad[0x67c];
    Entry *entries;
    unsigned count;
    void Run(short a, int b, int c);
};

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
};
struct Source;
struct Value
{
    void FUN_00983360();
};
struct Target
{
    void FUN_00983EA0(Source *);
    char unk0;
};
struct State
{
    int unk0;
    Target *unk4;
    char pad8[16];
    char *unk18;
    int unk1C;
};
struct Context
{
    void FUN_009535A0(Object *);
};
struct ScaleformContext
{
    void FUN_00953480();
};
Object **__fastcall FUN_009AE9F0(Context *, void *, Object **);
bool __fastcall FUN_00982F20(char *, void *, char *);
char *__fastcall FUN_00983430(State *, void *, unsigned);

Context *__fastcall FUN_00930D10(char *);
void __fastcall FUN_00951270(Context *);

// Updates a context selection and stores the resulting object.
// From src/ThirdParty_Scaleform/0x009BE990_FUN_009BE990.cpp
// FUNCTION: 0x009BE990
void FUN_009BE990(State *state)
{
    Target *result = state->unk4;
    ((Value *)result)->FUN_00983360();
    bool enabled = true;
    result->unk0 = 0;
    if (state->unk1C >= enabled)
        enabled = ((bool(__thiscall *)(char *, char *))FUN_00982F20)(
            ((char *(__thiscall *)(State *, unsigned))FUN_00983430)(state, 0), state->unk18);
    Context *context = FUN_00930D10(state->unk18);
    Object *obj;
    ((Object * *(__thiscall *)(Context *, Object **)) FUN_009AE9F0)(context, &obj);
    Object *selected = obj;
    if (!selected)
    {
        ((ScaleformContext *)context)->FUN_00953480();
        Object **p = ((Object * *(__thiscall *)(Context *, Object **)) FUN_009AE9F0)(context, &obj);
        if (*p)
            (*p)->unk8->first(*p);
        selected = *p;
        if (obj)
            obj->unk8->second(obj, 0);
    }
    if (enabled)
    {
        if (!selected)
            return;
        if (((bool(__thiscall *)(Object *))selected->vtable[45])(selected))
            context->FUN_009535A0(selected);
    }
    else
        FUN_00951270(context);
    if (selected)
    {
        state->unk4->FUN_00983EA0((Source *)selected);
        selected->unk8->second(selected, 0);
    }
}
