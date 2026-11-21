#include <string.h>
unsigned __fastcall FUN_0095DEE0(unsigned char****, void*, unsigned, unsigned*);
unsigned __fastcall FUN_0095E230(unsigned char****, void*, unsigned, unsigned char*);
typedef unsigned (__thiscall *ReadLength)(unsigned char****, unsigned, unsigned*);
typedef unsigned (__thiscall *ReadRecord)(unsigned char****, unsigned, unsigned char*);
// Compares encoded data in two objects.
// FUNCTION: 0x009D76C0
bool __fastcall FUN_009D76C0(unsigned char**** self, void* unused, unsigned pos, unsigned char**** other, unsigned otherPos)
{
    struct { unsigned len2, len1; } lengths;
    unsigned char a[12], b[12];
    struct { unsigned char**** p; unsigned char**** q; } readers;
    readers.p = (unsigned char****)((char*)self + 0x14);
    
    unsigned start = ((ReadLength)FUN_0095DEE0)(readers.p, pos, &lengths.len1) + pos;
    readers.q = (unsigned char****)((char*)other + 0x14);
    unsigned start2 = ((ReadLength)FUN_0095DEE0)(readers.q, otherPos, &lengths.len2) + otherPos;
    if (lengths.len1 != lengths.len2) return false;
    lengths.len1 >>= 1;
    while (lengths.len1--) {
        unsigned n = ((ReadRecord)FUN_0095E230)(readers.p, start, a);
        lengths.len2 = ((ReadRecord)FUN_0095E230)(readers.q, start2, b);
        if (n != lengths.len2 || memcmp(a, b, n)) return false;
        start += n;
        start2 += lengths.len2;
    }
    return true;

}

