class ScaleformState {
public:
    unsigned char pad[0x15];
    unsigned char unk15;
    int FUN_00915F70(int);
    int FUN_00916080(int);
    void FUN_009165C0(float* out);
};

// FUNCTION: 0x009165C0
void ScaleformState::FUN_009165C0(float* out) {
    unk15 = 0;
    int seed = FUN_00915F70(5);
    int value = FUN_00916080(seed);
    out[0] = (float)value;
    value = FUN_00916080(seed);
    out[2] = (float)value;
    value = FUN_00916080(seed);
    out[1] = (float)value;
    value = FUN_00916080(seed);
    out[3] = (float)value;
}
