struct FUN_0095F310_Data {
    int pad0[2];
    short a, b, c, d;
    void Convert(float* out);
};

// Converts four signed 16-bit coordinates to floats.
// FUNCTION: 0x0095F310
void FUN_0095F310_Data::Convert(float* out) {
    float values[4];
    values[0] = (float)a;
    values[1] = (float)b;
    values[2] = (float)c;
    values[3] = (float)d;
    out[0] = values[0];
    out[1] = values[1];
    out[2] = values[2];
    out[3] = values[3];
}

