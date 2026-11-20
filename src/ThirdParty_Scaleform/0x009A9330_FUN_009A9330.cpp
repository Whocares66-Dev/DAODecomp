#include <stdlib.h>

struct Fields { void FUN_00985A80(float value); };

struct Token { int type; const char* text; int unk8; };
struct TokenList { Token* items; unsigned count; };
struct FieldList { Fields** items; unsigned count; };

// Parses a numeric token and applies it to every field in the list.
// FUNCTION: 0x009A9330
void __stdcall FUN_009A9330(FieldList* fields, TokenList* tokens)
{
    Token* t = tokens->items;
    unsigned idx = 0;
    if (t[0].type == 2) {
        idx = 1;
        if (tokens->count < 2)
            return;
    }
    Token* tok = &t[idx];
    if (tok->type != 3)
        return;
    char* end = 0;
    const char* s = tok->text;
    float v = (float)strtod(s, &end);
    if (v != 0.0f) {
        for (unsigned i = 0; i < fields->count; i++)
            fields->items[i]->FUN_00985A80(v);
    }
}
