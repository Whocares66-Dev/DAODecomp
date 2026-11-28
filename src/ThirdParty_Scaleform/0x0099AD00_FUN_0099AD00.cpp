#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
namespace GMemory
{
void *__stdcall Alloc(unsigned int);
}
class GFxTextFormat
{
  public:
    int unk0;
    unsigned unk4, unk8;
    GFxTextFormat(void *);
};
__forceinline void *operator new(unsigned int, void *p)
{
    return p;
}
// Allocates a text format and replaces the owner's existing entry.
// FUNCTION: 0x0099AD00
GFxTextFormat *__fastcall FUN_0099AD00(void **owner)
{
    GFxTextFormat *p = (GFxTextFormat *)GMemory::Alloc(0xcc);
    GFxTextFormat *result;
    if (p)
    {
        p->unk4 = 0x56471e89;
        p->unk8 = 0x9fe1234a;
        result = new (p) GFxTextFormat(owner);
    }
    else
        result = 0;
    if (owner[7])
    {
        void *old = owner[7];
        void **table = ((void ***)old)[2];
        ((void(__fastcall *)(void *, int))table[1])(old, 0);
    }
    owner[7] = result;
    _ReadWriteBarrier();
    return result;
}
