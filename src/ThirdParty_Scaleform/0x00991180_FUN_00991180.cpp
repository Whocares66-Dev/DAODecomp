#include <intrin.h>

struct ScaleformUnknown {
    wchar_t* data;
    unsigned length;
    int FUN_00985120();
};

struct GFxTextCompositionString {
    char pad0[0x1c];
    ScaleformUnknown text;
    char pad24[0x14];
    unsigned start;
};

struct ScaleformWrapper {
    char pad0[0x1c];
    GFxTextCompositionString* composition;
    char pad20[8];
    unsigned unk28;
    char pad2C[4];
    struct { char pad0[0x1c]; unsigned start; }* paragraph;
    char pad34[0x18];
    struct {
        char pad0[0x1c];
        unsigned index;
        void FUN_00987A10(unsigned count);
    } iterator;
    char pad6C[0x3c];
    unsigned unkA8;
    void FUN_00991180(unsigned count);
};

// Advances through composition text and moves the paragraph iterator by the remaining count.
// FUNCTION: 0x00991180
void ScaleformWrapper::FUN_00991180(unsigned count) {
    if (composition && (unsigned)composition->text.FUN_00985120() > 0) {
        unsigned pos = paragraph->start + iterator.index;
        unsigned end = composition->start;
        if (pos > end)
            goto advance;
        unsigned n = pos + count;
        if (n >= end) {
            n = end - pos < count ? end - pos : count;
            unsigned size = (unsigned)composition->text.FUN_00985120();
            unsigned total = (volatile unsigned&)unk28 - n;
            _ReadWriteBarrier();
            total += count;
            if (total > size) {
                GFxTextCompositionString* current = composition;
                _ReadWriteBarrier();
                unsigned length = (unsigned)current->text.FUN_00985120();
                n = unk28 - length;
                _ReadWriteBarrier();
                GFxTextCompositionString* currentAgain = composition;
                _ReadWriteBarrier();
                n += count;
                unsigned size2 = (unsigned)currentAgain->text.FUN_00985120();
                unkA8 += size2;
                unk28 = size2;
            } else {
                unkA8 += count - n;
                unk28 = total;
            }
            count = n;
        }
    }
advance:
    if (count > 0) {
        iterator.FUN_00987A10(count);
        unkA8 += count;
    }
}
