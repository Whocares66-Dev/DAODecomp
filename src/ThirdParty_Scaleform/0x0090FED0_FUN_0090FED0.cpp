#include <string.h>
typedef struct { void FUN_0090F450(unsigned); } Output;
unsigned __stdcall FUN_0090E7B0(const char**);
// Decodes XML entities into the output.
// FUNCTION: 0x0090FED0
void FUN_0090FED0(const char* text, unsigned unused, Output* out)
{
    unsigned c = FUN_0090E7B0(&text);
    while (c) {
        if (c == '&') {
            if (!strncmp(text, "quot;", 5)) { out->FUN_0090F450('"'); return; }
            if (!strncmp(text, "apos;", 5)) { out->FUN_0090F450('\''); return; }
            if (!strncmp(text, "amp;", 4)) { out->FUN_0090F450('&'); return; }
            if (!strncmp(text, "lt;", 3)) { out->FUN_0090F450('<'); return; }
            if (!strncmp(text, "gt;", 3)) { out->FUN_0090F450('>'); return; }
            out->FUN_0090F450('&');
        } else {
            out->FUN_0090F450(c);
        }
        c = FUN_0090E7B0(&text);
    }
}


