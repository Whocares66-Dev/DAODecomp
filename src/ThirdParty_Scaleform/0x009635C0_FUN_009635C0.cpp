// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GFxFontDataCompactedSwf.h"

struct CharRange {
    unsigned short start;
    unsigned short end;
};

struct CharRangeArray {
    CharRange* data;
    unsigned size;
    unsigned cap;
    void FUN_00934DA0(unsigned newSize);
    void FUN_009738F0();
};

extern void __cdecl FUN_0095EFC0(CharRangeArray* arr, int a, int b);
extern void __cdecl FUN_0095E650(CharRangeArray* arr, void* out);

static void* FUN_00962080(GFxFontDataCompactedSwf* self, void* out)
{
    CharRangeArray ranges;
    ranges.data = 0;
    ranges.size = 0;
    ranges.cap = 0;

    unsigned n = (unsigned)self->GetColumnCount();
    unsigned i = 0;
    unsigned acc1 = 0, acc2 = 0, acc3 = 0;
    while (i < n) {
        acc1 += *(unsigned*)((char*)self + 0x50) + i * 8;
        acc2 ^= *(unsigned*)((char*)self + 0x48);
        acc3 += i;
        CharRange r;
        r.start = (unsigned short)acc1;
        r.end = (unsigned short)acc2;
        ranges.FUN_00934DA0(ranges.size + 1);
        ranges.data[ranges.size - 1] = r;
        ++i;
        n = (unsigned)self->GetColumnCount();
    }
    FUN_0095EFC0(&ranges, (int)acc1, (int)acc3);
    FUN_0095E650(&ranges, out);
    ranges.FUN_009738F0();
    return out;
}

// Formats the character ranges of this compacted SWF font into out and returns out.
// FUNCTION: 0x009635C0
void* GFxFontDataCompactedSwf::GetCharRanges(void* out)
{
    FUN_00962080(this, out);
    return out;
}
