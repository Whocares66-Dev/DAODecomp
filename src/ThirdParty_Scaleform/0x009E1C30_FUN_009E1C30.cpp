#include <math.h>
struct FUN_009DD370_Object { unsigned count, capacity; int* data; void Resize(unsigned, int); };
struct FUN_009E1C30_Object { int unk0; float unk4; FUN_009DD370_Object unk8; void FUN_009E1C30(float); };
// Builds a 256-entry power curve for the supplied exponent.
// FUNCTION: 0x009E1C30
void FUN_009E1C30_Object::FUN_009E1C30(float exponent) {
    if (exponent == 1.0f) { unk4 = exponent; unk8.count = 0; return; }
    unk8.Resize(256, 0);
    for (int i = 0; i < 256; ++i) {
        float v = (float)pow((float)(i / 255.0), exponent);
        unk8.data[i] = (unsigned)(v * 255.0 + 0.5);
    }
    unk4 = exponent;
}
