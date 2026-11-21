struct Stream {
    unsigned short* unk0;
    unsigned short* unk4;
    unsigned short* unk8;
    unsigned int unkC;
    char unk10;
    void FUN_009866A0();
    __forceinline void Advance() {
        unsigned short* p = unk4;
        unk0 = p;
        if (unk10 && *p == 0x26) FUN_009866A0();
        else if (p < unk8) { unkC = *p; unk4 = p + 1; }
    }
};
struct State {
    int unk0;
    Stream stream;
    void FUN_00987360();
};
// Scans through a comment terminator in the character stream.
// FUNCTION: 0x00987360
void State::FUN_00987360()
{
    int count = 0;
    while (stream.unkC && count != 3) {
        stream.Advance();
        if (stream.unkC == 0x2d) { if (count < 2) ++count; }
        else if (stream.unkC == 0x3e) { if (count == 2) count = 3; }
        else count = 0;
    }
    if (stream.unk0 < stream.unk8 && count == 3) stream.Advance();
}
