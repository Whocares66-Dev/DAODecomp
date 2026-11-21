struct Stream {
    char* unk0;
    char* unk4;
    char* unk8;
    int unkC;
    bool unk10;
    void FUN_00986310();
    __forceinline void advance();
};
int __stdcall FUN_0090E7B0(char**);
void Stream::advance() {
    unk0 = unk4;
    if (unk10 && *unk4 == '&') FUN_00986310();
    else if (unk4 < unk8) unkC = FUN_0090E7B0(&unk4);
}
struct Parser {
    int unk0;
    Stream stream;
    void FUN_00986FA0();
};
// Advances through a comment terminator and consumes the next character.
// FUNCTION: 0x00986FA0
void Parser::FUN_00986FA0() {
    int state = 0;
    while (stream.unkC && state != 3) {
        stream.advance();
        if (stream.unkC == '-') { if (state < 2) ++state; }
        else if (stream.unkC == '>') { if (state == 2) state = 3; }
        else state = 0;
    }
    if (stream.unk0 < stream.unk8 && state == 3) stream.advance();
}
