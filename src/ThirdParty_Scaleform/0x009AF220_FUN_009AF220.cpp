#include <intrin.h>
struct Data {
    unsigned flags;
    int pad04[3];
    int unk10;
    short unk14;
    unsigned short unk16;
    int unk18;
    char pad1c;
    signed char unk1D;
    char pad1e[10];
    short unk28;
};
// Computes the distance outside the range described by the record.
// FUNCTION: 0x009AF220
int __stdcall FUN_009AF220(Data* p, float value) {
    float start = (float)p->unk10;
    bool flag = (p->flags >> 31) != 0;
    if (value >= start) {
        int width;
        try { width = flag ? p->unk16 : p->unk18; } catch (...) { throw; }
        float extra = (float)(flag ? p->unk1D : p->unk28);
        if (value < (double)width + start + extra)
            return 0;
    }
    return (int)(start - value);
}





