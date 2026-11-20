int __cdecl _iswspace(unsigned int);
struct ParserState {
    unsigned short* unk0;
    unsigned short* unk4;
    unsigned short* unk8;
    unsigned int unkC;
    char unk10;
    void FUN_009866A0();
};
struct Parser {
    int unk0;
    ParserState state;
    void FUN_00987300();
};
// Advances over whitespace in the input stream.
// FUNCTION: 0x00987300
void Parser::FUN_00987300() {
    ParserState* p = &state;
    if (state.unk0 < state.unk8) do {
        unsigned int c = state.unkC;
        if (!_iswspace(c)) return;
        p->unk0 = p->unk4;
        if (p->unk10 && *p->unk0 == '&') {
            p->FUN_009866A0();
        } else if (p->unk0 < p->unk8) {
            p->unkC = *p->unk0;
            p->unk4 = p->unk0 + 1;
        }
    } while (p->unk0 < p->unk8);
}

