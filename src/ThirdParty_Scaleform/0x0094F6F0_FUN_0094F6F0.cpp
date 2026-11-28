#include <windows.h>
namespace GMemory
{
void __stdcall Free(void *);
}
struct FUN_0097B320_t
{
    int refs;
    void ReleasePair();
};
struct Value
{
    unsigned char type;
    char pad[15];
    void FUN_00983360();
};
struct Callback
{
    char pad[8];
    void(__fastcall **vtable)(Callback *, int);
};
struct PairValue
{
    Value value;
    Callback *cb;
    __forceinline void cleanup()
    {
        Callback *q = cb;
        if (q)
            q->vtable[1](q, 0);
        if (value.type >= 5)
            value.FUN_00983360();
    }
};
struct Ref
{
    char pad[8];
    LONG refs;
};
struct FUN_0094F6F0_t
{
    char pad[12];
    Ref *ref;
    char pad10[4];
    FUN_0097B320_t *pair;
    char pad18[4];
    Value a;
    Value b;
    PairValue c;
    PairValue d;
    void FUN_0094F6F0();
};
// Releases four values and their associated references.
// FUNCTION: 0x0094F6F0
void FUN_0094F6F0_t::FUN_0094F6F0()
{
    d.cleanup();
    c.cleanup();
    if (b.type >= 5)
        b.FUN_00983360();
    if (a.type >= 5)
        a.FUN_00983360();
    FUN_0097B320_t *p = pair;
    if (p && --p->refs <= 0)
    {
        p->ReleasePair();
        GMemory::Free(p);
    }
    Ref *r = ref;
    if (InterlockedExchangeAdd(&r->refs, -1) - 1 == 0)
        GMemory::Free(r);
}
