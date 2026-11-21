#include <math.h>
extern unsigned int DAT_00AE12A0[];
extern unsigned int DAT_00AE16A0[];
unsigned int* LowerBoundU32(unsigned int*, unsigned int*, const unsigned int&);
struct Result { bool unk0; unsigned int unk4; };
// Updates a capacity and reports whether a larger size was selected.
// FUNCTION: 0x0042E400
void __fastcall FUN_0042E400(float* self, void*, Result* __restrict result, unsigned int count, float a, float b)
{
    unsigned int total = (unsigned int&)b + (unsigned int&)a;
    if (total > *(unsigned int*)(self + 2)) {
        if (count == 1) count = 0;
        float& needed = b;
        needed = (float)total / self[0];
        float current = (float)count;
        if (needed > current) {
            current *= self[1];
            needed = *(needed < current ? &current : &needed);
            float chosen = needed;
            unsigned int selected = *LowerBoundU32(DAT_00AE12A0, DAT_00AE16A0, (unsigned int)chosen);
            float size = (float)selected * self[0];
            *(unsigned int*)(self + 2) = (unsigned int)(float)ceil(size);
            result->unk4 = selected;
            result->unk0 = true;
            return;
        }
        float size = current * self[0];
        *(unsigned int*)(self + 2) = (unsigned int)(float)ceil(size);
    }
    result->unk4 = 0;
    result->unk0 = false;
}
