struct ParserState {
    char* unk0; char* unk4; char* unk8; int unkC; bool unk10;
    void FUN_00986310();
    __forceinline bool advance();
};
struct Parser {
    int unk0; ParserState state;
    void FUN_00987180(void*, void*);
    bool FUN_00988D10(void*, void*);
};
int __stdcall FUN_0090E7B0(char**);
__forceinline bool ParserState::advance() {
    unk0 = unk4;
    if (unk10 && *unk4 == '&') { FUN_00986310(); return true; }
    if (unk4 < unk8) unkC = FUN_0090E7B0(&unk4);
    return true;
}
// Advances the parser after a closing delimiter.
// FUNCTION: 0x00988D10
bool Parser::FUN_00988D10(void* a, void* b) {
    bool result = false;
    if (unk0 == 4) {
        FUN_00987180(a, b);
        if (state.unkC == 0x3e) {
            unk0 = 0x8004;
            result = state.advance();
        }
        else unk0 = 1;
    }
    return result;
}
