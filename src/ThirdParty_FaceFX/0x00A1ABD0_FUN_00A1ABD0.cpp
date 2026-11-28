// best attempt, score 8 (0 = match), GPT-6.1 Sol (Codex): Score 8; all 253
// function bytes identical, zero byte differences. Forceinline template Swap
// for pointer/capacity/size fixes prior scheduling at +0xAC through +0xC7.
// Same-class temporary unchanged; volatile casts worsened registers/frame; swap
// helper variants and order permutations did not improve. TOOL BUG:
// tools/daodb.py names_agree line 283 searches FUN_00A1ABD0 inside
// compiler-generated EH symbols and incorrectly requires the handler at
// 0x00AC9A89 and funcinfo at 0x00BE50D8 to equal the parent function address.
// Both library names are empty; EH bytes compare correctly. Retained required
// FUN name rather than inventing a name to bypass checking. Coordinator should
// fix compiler-generated symbol name validation and rerun.
#include <new>
namespace OC3Ent
{
namespace Face
{
void *__cdecl FxAlloc(unsigned);
void __cdecl FxFree(void *, unsigned);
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
    Destination(const Destination &x)
    {
        Copy((const ArrayLike *)&x);
    }
};
struct Element
{
    int a, b;
    Destination data;
    Element(const Element &x) : a(x.a), b(x.b), data(x.data)
    {
    }
};
void FUN_00A1AB80(int, int);
struct Buffer
{
    Element *ptr;
    unsigned capacity, size;
    Buffer(unsigned n)
    {
        Element *p;
        if (n == 0)
            p = 0;
        else
            p = (Element *)OC3Ent::Face::FxAlloc(n * 20);
        ptr = p;
        capacity = n;
        size = 0;
    }
    ~Buffer()
    {
        FUN_00A1AB80((int)ptr, (int)(ptr + size));
        OC3Ent::Face::FxFree(ptr, capacity * 20);
    }
};
template <class T> __forceinline void Swap(T &a, T &b)
{
    T t = a;
    a = b;
    b = t;
}
struct FxArray
{
    Element *ptr;
    unsigned capacity, size;
    void FUN_00A1ABD0(unsigned);
};
// Allocates a larger buffer and copies the existing elements into it.
// FUNCTION: 0x00A1ABD0
void FxArray::FUN_00A1ABD0(unsigned n)
{
    if (n > capacity)
    {
        Buffer tmp(n);

        while (tmp.size < size)
        {
            Element *src = ptr + tmp.size;
            Element *p = tmp.ptr + tmp.size;
            new (p) Element(*src);
            ++tmp.size;
        }
        Swap(ptr, tmp.ptr);
        Swap(capacity, tmp.capacity);
        Swap(size, tmp.size);
    }
}
