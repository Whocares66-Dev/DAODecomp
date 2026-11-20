int __cdecl _iswspace(unsigned int);
unsigned int __stdcall FUN_0090E7B0(char**);
struct ParserState {
    char* current;
    char* next;
    char* end;
    unsigned int character;
    char entities;
    void FUN_00986310();
};
struct Parser {
    int unk0;
    ParserState state;
    void FUN_00986F40();
};
// Skips whitespace while advancing the parser state.
// FUNCTION: 0x00986F40
void Parser::FUN_00986F40() {
    ParserState* s = &state;
    while (s->current < s->end) {
        unsigned int c = state.character; if (!_iswspace(c)) return;
        s->current = s->next;
        if (s->entities && *s->next == '&') s->FUN_00986310();
        else if (s->next < s->end) s->character = FUN_0090E7B0(&s->next);
    }
}


