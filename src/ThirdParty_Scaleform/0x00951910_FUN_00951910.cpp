struct Object;
struct Dispatch
{
    void *unk0;
    void(__fastcall *release)(Object *, int);
};
struct Object
{
    int unk0;
    int unk4;
    Dispatch *unk8;
};
struct State
{
    Object *unk0;
    Object *unk4;
    unsigned char unk8;
};
void __fastcall FUN_00980BF0(State *state);

struct Pair
{
    int pad[2];
    int *second;
    int *first;
    void ReleasePair();
};
struct Owner
{
    int pad[3];
    int refCount;
    void FUN_009802B0();
};
struct Holder
{
    Owner *owner;
    Object *obj;
    Pair *pair;
    State state;
};
namespace GMemory
{
void __stdcall Free(void *ptr);
}

// Releases the held pair, object and owner reference.
// FUNCTION: 0x00951910
void __fastcall FUN_00951910(Holder *h)
{
    FUN_00980BF0(&h->state);
    Pair *p = h->pair;
    if (p)
    {
        if (--*(int *)p <= 0)
        {
            p->ReleasePair();
            GMemory::Free(p);
        }
    }
    Object *o = h->obj;
    if (o)
        o->unk8->release(o, 0);
    Owner *ow = h->owner;
    if (--ow->refCount == 0)
        ow->FUN_009802B0();
}
