struct FUN_00916630_Stream {
    char pad0[0x15];
    bool flag15;
    char pad16[0x12];
    int pos;
    int end;
    int unk30;
    char* data;
    void FUN_00915D20();
    // Reads three bytes into a colour (B,G,R order), alpha 0xff.
    void ReadRGB(unsigned char* out);
};

// FUNCTION: 0x00916630
void FUN_00916630_Stream::ReadRGB(unsigned char* out) {
    flag15 = false;
    if (end - pos < 1) FUN_00915D20();
    { int p = pos; char c = data[p]; pos = p + 1; out[2] = c; }
    flag15 = false;
    if (end - pos < 1) FUN_00915D20();
    { int p = pos; char c = data[p]; pos = p + 1; out[1] = c; }
    flag15 = false;
    if (end - pos < 1) FUN_00915D20();
    { int p = pos; char c = data[p]; pos = p + 1; out[0] = c; }
    out[3] = 0xff;
}
