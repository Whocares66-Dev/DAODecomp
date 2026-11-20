#include <intrin.h>
struct GMatrix2D { void SetIdentity(); };
struct ScaleformThing {
    int unk00, unk04, unk08, unk0C, unk10, unk14, unk18, unk1C, unk20;
    GMatrix2D matrix;
    void FUN_009D68A0(int, int, int, float, int);
    ScaleformThing* FUN_009D6A60(int a, int b, int c, float d, int e);
};
// Forwards initialization values after clearing state and setting its matrix identity.
// FUNCTION: 0x009D6A60
ScaleformThing* ScaleformThing::FUN_009D6A60(int a, int b, int c, float d, int e) {
    unk00 = 0; unk08 = 0; unk0C = 0; unk10 = 0; unk14 = 0;
    int* matrixBase = (int*)&matrix;
    *(matrixBase - 3) = 0;
    matrix.SetIdentity();
    FUN_009D68A0(a, b, c, d, e);
    return this;
}
