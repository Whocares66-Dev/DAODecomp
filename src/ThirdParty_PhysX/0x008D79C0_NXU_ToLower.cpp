// NXU::ToLower: ASCII lower-case of one character (TinyXML-style helper).
// FUNCTION: 0x008D79C0
static char ToLower(char c)
{
    if (c >= 'A' && c <= 'Z')
        c += 32;
    return c;
}

// Caller in the same file so the compiler gives ToLower its register
// convention.
bool NXU_StringEqualNoCase(const char *a, const char *b)
{
    while (*a && *b)
    {
        if (ToLower(*a) != ToLower(*b))
            return false;
        a++;
        b++;
    }
    return *a == *b;
}
