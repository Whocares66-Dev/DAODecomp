extern "C" int __cdecl iswalnum(unsigned int);
struct FUN_00986CD0 { void Update(); };
struct ParserState {
    unsigned short *unk0, *unk4, *unk8;
    unsigned int unkC;
    char unk10;
    void FUN_009866A0();
    __forceinline void Advance() {
        unk0 = unk4;
        if (unk10 && *unk0 == '&') FUN_009866A0();
        else if (unk0 < unk8) { unkC = *unk0; unk4 = unk0 + 1; }
    }
};
struct Parser {
    int unk0;
    ParserState state;
    void FUN_00987300();
    void FUN_00987410();
};
// Parses an attribute name and quoted value.
// FUNCTION: 0x00987410
void Parser::FUN_00987410() {
    if (unk0 == 7) {
        FUN_00987300();
        ParserState* p = &state;
        if (p->unk0 < p->unk8) do {
            unsigned int c = state.unkC;
            if (!iswalnum(c) || state.unkC == '=') break;
            p->Advance();
        } while (p->unk0 < p->unk8);
        if (p->unk0 >= p->unk8) { unk0 = 1; return; }
        if (state.unkC == '=') {
            ((FUN_00986CD0*)p)->Update();
            FUN_00987300();
            unk0 = 8;
        } else {
            if (state.unkC == '/' || state.unkC == '>') unk0 = 9;
            else unk0 = 1;
            return;
        }
    } else if (unk0 != 8) return;
    unsigned int quote = state.unkC;
    if (quote != '"' && quote != '\'') { unk0 = 1; return; }
    ParserState* p = &state;
    do { p->Advance(); } while (p->unk0 < p->unk8 && state.unkC != quote);
    if (p->unk0 >= p->unk8) { unk0 = 1; return; }
    state.Advance();
    FUN_00987300();
    if (state.unkC == '>' || state.unkC == '/') unk0 = 9;
    else unk0 = 7;
}
