extern "C" int __cdecl _iswspace(unsigned int);
struct ParserInput {
    const unsigned short* current;
    const unsigned short* next;
    const unsigned short* end;
    unsigned int character;
    bool entities;
    void FUN_009866A0();
    __forceinline bool hasMore() const { return current < end; }
    __forceinline void advance() {
        current = next;
        if (entities && *next == '&') FUN_009866A0();
        else if (next < end) character = *next++;
    }
};
struct Parser {
    int type;
    ParserInput input;
    void FUN_00987290();
};
// Advances over an unquoted token until a delimiter or whitespace.
// FUNCTION: 0x00987290
void Parser::FUN_00987290() {
    if (type == 2 && input.current < input.end) {
        do {
            unsigned int c = input.character;
            if (c == '=' || c == '>' || c == '<' || c == '/' || _iswspace(c))
                return;
            input.advance();
        } while (input.hasMore());
    }
}
