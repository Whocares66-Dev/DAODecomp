unsigned int __stdcall FUN_0090E7B0(char**);
struct ParserState {
    char* current; char* next; char* end; unsigned int character; char entities;
    void FUN_00986310();
};
struct Parser {
    int unk0; ParserState state;
    void FUN_00987180(void*, void*);
    void FUN_00986F40();
    bool FUN_00988C80(void*, void*);
};
// Advances the parser and selects the next state.
// FUNCTION: 0x00988C80
bool Parser::FUN_00988C80(void* a, void* b) {
    bool result = false;
    if (unk0 == 2) {
        FUN_00987180(a, b);
        result = true;
        if (state.character == '>') {
            unk0 = 0x8002;
            ParserState* s = &state;
            s->current = s->next;
            if (s->entities && *s->next == '&') s->FUN_00986310();
            else if (s->next < s->end) s->character = FUN_0090E7B0(&s->next);
        } else if (state.character == '/') {
            unk0 = 6;
        } else {
            unk0 = 7;
            FUN_00986F40();
        }
    }
    return result;
}
