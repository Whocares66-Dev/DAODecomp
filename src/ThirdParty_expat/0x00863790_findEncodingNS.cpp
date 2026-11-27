// expat xmltok.c: findEncodingNS (the namespace instance, xmltok_ns.c) with its static helpers streqci (0x008627F0)
// and getEncodingIndex (0x008632C0) in the same translation unit (their register conventions come from that).

extern void *encodingsNS[];

// Case-insensitive compare of s1 against an upper-case ASCII keyword.
static int streqci(const char *s1, const char *s2)
{
    for (;;) {
        char c1 = *s1++;
        char c2 = *s2++;
        if (0x61 <= c1 && c1 <= 0x7a)
            c1 += (char)(0x41 - 0x61);
        if (0x61 <= c2 && c2 <= 0x7a)
            c2 += (char)(0x41 - 0x61);
        if (c1 != c2)
            return 0;
        if (!c1)
            break;
    }
    return 1;
}

static int getEncodingIndex(const char *name)
{
    static const char *encodingNames[] = {
        "ISO-8859-1",
        "US-ASCII",
        "UTF-8",
        "UTF-16",
        "UTF-16BE",
        "UTF-16LE",
    };
    int i;
    if (name == 0)
        return -1;
    for (i = 0; i < (int)(sizeof(encodingNames) / sizeof(encodingNames[0])); i++) {
        if (streqci(name, encodingNames[i]))
            return i;
    }
    return -1;
}

// ENCODING fields used here: utf8Convert at +0x3c, minBytesPerChar at +0x44.
// FUNCTION: 0x00863790
void * __cdecl findEncodingNS(void *enc, const char *ptr, const char *end)
{
    typedef int (__cdecl *Utf8Convert)(void *, const char **, const char *, char **, const char *);
    char buf[128];
    char *p = buf;
    int i;
    (*(Utf8Convert *)((char *)enc + 0x3c))(enc, &ptr, end, &p, p + 127);
    if (ptr != end)
        return 0;
    *p = 0;
    if (streqci(buf, "UTF-16") && *(int *)((char *)enc + 0x44) == 2)
        return enc;
    i = getEncodingIndex(buf);
    if (i == -1)
        return 0;
    return encodingsNS[i];
}
