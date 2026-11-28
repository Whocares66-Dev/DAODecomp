// best attempt, score 6 (0 = match), GPT-6.1 Sol (Codex): Best score 6, same
// 336 bytes, zero reference problems; only instruction order at +0xCB through
// +0xD0 differs: original loads new capacity into edx before storing the new
// pointer, ours stores the pointer first. Explicit zero-first allocator if/else
// plus explicit capacity-growth if/else moved cold growth block to its exact
// original location (score 140); sequential field swaps reached 26;
// _ReadWriteBarrier between swaps reached 6. Explicit newcap temporary and
// additional barrier did not move its spill reload before pointer store. Tested
// ternaries, growth helpers, constructor initializer order, allocation helpers,
// same-type temporary, swap helpers and volatile fields; these worsened
// baseline. Remaining suspect is scheduling of the saved new capacity reload
// during pointer/capacity swap.
#include <intrin.h>
#include <new>
namespace OC3Ent
{
namespace Face
{
void *FxAlloc(unsigned);
void FxFree(void *, unsigned);
} // namespace Face
} // namespace OC3Ent
struct ArrayLike
{
    float *ptr;
    int pad;
    unsigned size;
};
struct Destination
{
    float *ptr;
    unsigned size;
    unsigned used;
    Destination *Copy(const ArrayLike *);
};
struct Sub
{
    float *ptr;
    unsigned size, used;
    Sub(const Sub &x)
    {
        ((Destination *)this)->Copy((const ArrayLike *)&x);
    }
    ~Sub();
};
struct Object
{
    int a, b;
    Sub sub;
};
void FUN_00A1AA50(Object *, const Object *);
void FUN_00A1AB80(int, int);
struct Buffer
{
    Object *ptr;
    unsigned capacity, used;
    Buffer(unsigned n)
    {
        if (!n)
            ptr = 0;
        else
            ptr = (Object *)OC3Ent::Face::FxAlloc(n * 20);
        capacity = n;
        used = 0;
    }
    ~Buffer()
    {
        FUN_00A1AB80((int)ptr, (int)(ptr + used));
        OC3Ent::Face::FxFree(ptr, capacity * 20);
    }
};
struct Container
{
    Object *ptr;
    unsigned capacity, used;
    void FUN_00A1ACD0(const Object *);
};
// Appends an object, growing the backing array when necessary.
// FUNCTION: 0x00A1ACD0
void Container::FUN_00A1ACD0(const Object *value)
{
    if (used >= capacity)
    {
        unsigned n;
        if (!capacity)
            n = 1;
        else
            n = capacity * 2;
        Buffer tmp(n);
        while (tmp.used < used)
        {
            Object *src = ptr + tmp.used;
            Object *dst = tmp.ptr + tmp.used;
            new (dst) Object(*src);
            ++tmp.used;
        }
        FUN_00A1AA50(tmp.ptr + tmp.used, value);
        Object *old = ptr;
        _ReadWriteBarrier();
        ptr = tmp.ptr;
        tmp.ptr = old;
        unsigned oldcap = capacity;
        capacity = tmp.capacity;
        tmp.capacity = oldcap;
        _ReadWriteBarrier();
        unsigned oldused = used;
        used = tmp.used + 1;
        tmp.used = oldused;
    }
    else
    {
        FUN_00A1AA50(ptr + used, value);
        ++used;
    }
}
