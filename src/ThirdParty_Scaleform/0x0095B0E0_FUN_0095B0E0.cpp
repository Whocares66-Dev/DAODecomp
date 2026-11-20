class GFxMovieRoot {
public:
    char pad0[0x88];
    float unk88;
    float unk8C;
    float unk90;
    float unk94;
    float* vfunction27(float* out);
};
float FUN_00915B20(float value);

// FUNCTION: 0x0095B0E0
float* GFxMovieRoot::vfunction27(float* out) {
    *out = FUN_00915B20(unk88);
    out[1] = FUN_00915B20(unk8C);
    out[2] = FUN_00915B20(unk90);
    out[3] = FUN_00915B20(unk94);
    return out;
}
