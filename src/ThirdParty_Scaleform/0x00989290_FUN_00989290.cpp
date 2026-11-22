#include <intrin.h>
struct Buffer { int pad[6]; unsigned short* data; unsigned int capacity, length; void Append(const void*, unsigned int); };
struct FUN_00985840_Class { void Append(unsigned int); };
struct ParserState {
    unsigned short* current;
    unsigned short* next;
    unsigned short* end;
    unsigned int ch;
    bool entities;
    void FUN_009866A0();
    __forceinline void Advance() {
        current = next;
        if (entities && *current == '&') FUN_009866A0();
        else if (current < end) { ch = *current; next = current + 1; }
    }
};
struct Parser {
    int kind;
    ParserState state;
    unsigned short* data;
    unsigned int capacity, length;
    void FUN_00987300();
    bool FUN_00989290(unsigned short** out, int* count);
};
// Reads a quoted attribute value from the parser.
// FUNCTION: 0x00989290
bool Parser::FUN_00989290(unsigned short** out, int* count) {
    bool result = false;
    if (kind == 8) {
        unsigned int quote = state.ch;
        if (quote == '"' || quote == '\'') {
            ParserState* p = &state;
            p->Advance();
            *out = p->current;
            *count = 0;
            bool old = p->entities;
            bool copied = false;
            p->entities = true;
            if (!old && *p->current == '&') p->FUN_009866A0();
            if ((unsigned short* volatile&)p->current < p->end) do {
                if (state.ch == quote) break;
                if (!p->entities || *p->current != '&') {
                    if (copied) ((Buffer*)this)->Append((unsigned short* volatile&)p->current, p->next - p->current);
                    else *count += p->next - p->current;
                } else {
                    if (!copied) {
                        length = 0;
                        ((Buffer*)this)->Append(*out, *count);
                        copied = true;
                    }
                    ((FUN_00985840_Class*)this)->Append(state.ch);
                }
                p->Advance();
            } while ((unsigned short* volatile&)p->current < p->end);
            state.entities = false;
            if (copied) { *out = data; *count = length; }
            if (p->current >= p->end) kind = 1;
            else {
                _ReadWriteBarrier();
                result = true;
                p->Advance();
                FUN_00987300();
                if (state.ch == '>' || state.ch == '/') kind = 9;
                else kind = 7;
            }
        } else kind = 1;
    }
    if (state.current >= state.end) kind = 1;
    return result;
}

