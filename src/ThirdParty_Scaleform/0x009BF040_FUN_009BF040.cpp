namespace GMemory
{
void __stdcall Free(void *);
}
struct FUN_0097B320_t
{
    int refs;
    void ReleasePair();
};
struct RefCount
{
    int count;
    RefCount *FUN_0097DC20();
};
struct RefThingCtor
{
    unsigned char tag;
    int pad[3];
    RefThingCtor *FUN_00982C00(RefCount *);
};
struct Value
{
    unsigned char type;
    unsigned char pad1, pad2, pad3;
    int value;
    int pad4, pad5;
    void FUN_00983360();
    void FUN_00983480(const Value *);
};
void __fastcall FUN_00983480(Value *, void *, const Value *);
struct GFxArrayData
{
    Value *data;
    unsigned size, capacity;
    void FUN_00924320(unsigned);
};
struct Tail
{
    void FUN_00924FF0(const GFxArrayData &);
};
struct Dispatch
{
    void *unk0;
    void(__fastcall *release)(void *, int);
};
struct Object
{
    char pad[8];
    Dispatch *table;
};
struct Action
{
    int unk0, type;
    FUN_0097B320_t *pair;
    Object *object;
    char pad[28];
    void (*callback)();
    Tail tail;
};
struct GFxMovieRoot
{
    Action *InsertEmptyAction(int);
};
struct LookupData
{
    RefCount *FUN_0094E080(int);
};
struct Root
{
    char pad[0xa18];
    GFxMovieRoot movie;
};
Root *__fastcall FUN_00930D10(char *);
void FUN_009BE3E0();
// Queues an action with two supplied values.
// FUNCTION: 0x009BF040
void __cdecl FUN_009BF040(char *object, RefCount *ref, int value)
{
    GFxArrayData a = {0, 0, 0};
    Value v;
    if (ref)
    {
        RefThingCtor *p = ((RefThingCtor *)&v)->FUN_00982C00(ref);
        a.FUN_00924320(1);
        a.data->FUN_00983480((Value *)p);
    }
    else
    {
        v.type = 1;
        a.FUN_00924320(1);
        a.data->FUN_00983480(&v);
    }
    if (v.type >= 5)
        v.FUN_00983360();
    v.type = 4;
    v.value = value;
    unsigned n = a.size + 1;
    a.FUN_00924320(n);
    a.data[n - 1].FUN_00983480(&v);
    if (v.type >= 5)
        v.FUN_00983360();
    Root *root = FUN_00930D10(object);
    Action *action = root->movie.InsertEmptyAction(4);
    RefCount *r = ((LookupData *)FUN_00930D10(object))->FUN_0094E080(0);
    action->type = 4;
    r = r->FUN_0097DC20();
    if (r)
        ++r->count;
    FUN_0097B320_t *old = action->pair;
    if (old && --old->refs <= 0)
    {
        old->ReleasePair();
        GMemory::Free(old);
    }
    *(FUN_0097B320_t *volatile *)&action->pair = (FUN_0097B320_t *)r;
    Object *obj = *(Object *volatile *)&action->object;
    if (obj)
        obj->table->release(obj, 0);
    Object **op = &action->object;
    *op = 0;
    action->callback = FUN_009BE3E0;
    action->tail.FUN_00924FF0(a);
    a.FUN_00924320(0);
    if (a.data)
        GMemory::Free(a.data);
}
