typedef struct {
    void FUN_0090F450(unsigned);
    void FUN_0090F610(const char*, int);
} Output;
unsigned __stdcall FUN_0090E7B0(const char**);

// Encodes XML-sensitive characters into the output.
// FUNCTION: 0x0090FE40
void FUN_0090FE40(const char* text, unsigned unused, Output* out)
{
    unsigned c = FUN_0090E7B0(&text);
    while (c) {
        if (c == '<') out->FUN_0090F610("&lt;", 4);
        else if (c == '>') out->FUN_0090F610("&gt;", 4);
        else if (c == '"') out->FUN_0090F610("&quot;", 6);
        else if (c == '\'') out->FUN_0090F610("&apos;", 6);
        else if (c == '&') out->FUN_0090F610("&amp;", 5);
        else out->FUN_0090F450(c);
        c = FUN_0090E7B0(&text);
    }
}

