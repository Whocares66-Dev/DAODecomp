struct GFxMovieDefImpl {
    int pad00[7];
    struct { int pad00[4]; struct { int pad00[7]; struct { int pad00[11]; float rect[4]; } *unk1C; } *unk10; } *unk1C;
    float vfunction7();
};
float FUN_00915B20(float);
double __cdecl ceil(double);
__forceinline float height(float (&r)[4]) { return r[3]-r[1]; }
// Calculates the rounded scaled difference between two bounds.
// FUNCTION: 0x00918520
float GFxMovieDefImpl::vfunction7() {
    float value = height(unk1C->unk10->unk1C->rect);
    value = FUN_00915B20(value);
    return (float)ceil((double)value);
}
