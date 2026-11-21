int __cdecl _iswspace(unsigned int);
int __stdcall FUN_0090E7B0(char**);
struct State {
    char* current;
    char* next;
    char* end;
    int value;
    bool entities;
    void FUN_00986310();
};
struct Parser {
    int type;
    State state;
    void FUN_00986ED0();
};
// Advances over an unquoted token until a delimiter or whitespace.
// FUNCTION: 0x00986ED0
void Parser::FUN_00986ED0() {
    if (type == 2 && state.current < state.end) {
        State* s = &state;
        do {
            int c = state.value;
            if (c == '=' || c == '>' || c == '<' || c == '/' || _iswspace(c)) return;
            s->current = s->next;
            if (s->entities && *s->next == '&') s->FUN_00986310();
            else if (s->next < s->end) s->value = FUN_0090E7B0(&s->next);
        } while (s->current < s->end);
    }
}


