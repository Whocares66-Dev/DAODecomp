class FUN_00916630_Stream {
public:
    char pad0[0x15];
    char unk15;
    int FUN_00916010();
    unsigned FUN_00915F70(int);
    int FUN_00916080(unsigned);
    void FUN_009164B0(float*);
};

// Reads four scale and four translation values from the stream.
// FUNCTION: 0x009164B0
void FUN_00916630_Stream::FUN_009164B0(float* out) {
    unk15 = 0;
    int hasAdd = FUN_00916010();
    int hasMul = FUN_00916010();
    unsigned bits = FUN_00915F70(4);

    if (hasMul) {
        out[0] = (float)(FUN_00916080(bits) * 0.00390625);
        out[2] = (float)(FUN_00916080(bits) * 0.00390625);
        out[4] = (float)(FUN_00916080(bits) * 0.00390625);
        out[6] = (float)(FUN_00916080(bits) * 0.00390625);
    } else {
        out[0] = 1.0f;
        out[2] = 1.0f;
        out[4] = 1.0f;
        out[6] = 1.0f;

    }

    if (hasAdd) {
        out[1] = (float)FUN_00916080(bits);
        out[3] = (float)FUN_00916080(bits);
        out[5] = (float)FUN_00916080(bits);
        out[7] = (float)FUN_00916080(bits);
    } else {
        out[1] = 0.0f;
        out[3] = 0.0f;
        out[5] = 0.0f;
        out[7] = 0.0f;
    }
}




