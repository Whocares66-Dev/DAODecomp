#include <intrin.h>
namespace GMemory
{
void __stdcall Free(void *);
}
struct Entry;
struct Ops
{
    void *unk0;
    void(__fastcall *release)(Entry *, int);
};
struct Entry
{
    void *unk0;
    void *unk4;
    Ops *ops;
};
struct FUN_0097B320_t
{
    int refs;
    void ReleasePair();
};
struct State
{
    int pad[4];
};
void __fastcall FUN_00980BF0(State *);
struct FUN_00924320_t
{
    void FUN_00924320(int);
};
struct FUN_00927540_t
{
    FUN_00927540_t *next;
    int unk4;
    FUN_0097B320_t *unk8;
    Entry *unkC;
    int pad10[4];
    State state;
    FUN_00924320_t data;
};
void __fastcall FUN_00927540(FUN_00927540_t *);
struct FUN_00956780_t
{
    char pad0[0x58];
    FUN_00927540_t *head;
    int unk5C;
    unsigned count;
    void FUN_00956780(FUN_00927540_t *);
};
// Releases an entry's resources and returns it to the cache or frees it.
// FUNCTION: 0x00956780
void FUN_00956780_t::FUN_00956780(FUN_00927540_t *p)
{
    p->unk4 = 0;
    _ReadWriteBarrier();
    if (p->unkC)
        p->unkC->ops->release(p->unkC, 0);
    p->unkC = 0;
    _ReadWriteBarrier();
    FUN_0097B320_t *ref = p->unk8;
    if (ref && --ref->refs <= 0)
    {
        ref->ReleasePair();
        GMemory::Free(ref);
    }
    p->unk8 = 0;
    FUN_00980BF0(&p->state);
    p->data.FUN_00924320(0);
    if (count < 50)
    {
        p->next = head;
        ++count;
        head = p;
    }
    else
    {
        FUN_00927540(p);
        GMemory::Free(p);
    }
}
