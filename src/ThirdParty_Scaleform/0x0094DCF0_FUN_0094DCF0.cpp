#include <intrin.h>
struct Result { int unk0; int unk4; unsigned short unk8; unsigned char unkA; unsigned char unkB; unsigned char unkC; };
Result* FUN_0094DB90();
// Initializes the returned Scaleform record fields.
// FUNCTION: 0x0094DCF0
void __stdcall FUN_0094DCF0(unsigned short a, unsigned char b, int c, unsigned char d, unsigned char e) {
    volatile Result* p = FUN_0094DB90();
    p->unk0 = 1;
    p->unk8 = a; p->unkA = b; p->unk4 = c; p->unkB = e; p->unkC = d;
}
