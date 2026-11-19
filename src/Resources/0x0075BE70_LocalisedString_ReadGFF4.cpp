// Candidate for 0x0075BE70 LocalisedString::ReadGFF4.

void* __cdecl FUN_0075BD30(void* out, const void* base, int offset);

class LocalisedString {
public:
    static void* __cdecl ReadGFF4(void* out, const void* base, int offset);
};

// FUNCTION: 0x0075BE70
void* __cdecl LocalisedString::ReadGFF4(void* out, const void* base, int offset)
{
    volatile int unused = 0;
    FUN_0075BD30(out, base, offset);
    return out;
}
