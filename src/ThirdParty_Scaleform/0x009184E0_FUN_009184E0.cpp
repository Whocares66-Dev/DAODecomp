#include <math.h>
float FUN_00915B20(float);
class GFxMovieDefImpl {
public:
    char pad0[0x1c];
    struct { char pad0[0x10]; struct { char pad0[0x1c]; struct { char pad0[0x2c]; float unk2C; char pad30[4]; float unk34; } *unk1C; } *unk10; } *unk1C;
    float FUN_009184E0();
};
__forceinline float difference(const float* p) { return p[2] - p[0]; }
// Returns the rounded-up transformed difference of two stored values.
// FUNCTION: 0x009184E0
float GFxMovieDefImpl::FUN_009184E0() {
    float v = FUN_00915B20(difference(&unk1C->unk10->unk1C->unk2C));
    return (float)ceil((double)v);
}
