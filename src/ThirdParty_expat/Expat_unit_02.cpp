struct XML_ParserStruct
{
    int pad[0x11c / 4];
    int errorCode;
};

// From src/ThirdParty_expat/0x00852E20_XML_GetErrorCode.cpp
// FUNCTION: 0x00852E20
int __cdecl XML_GetErrorCode(XML_ParserStruct *parser)
{
    return parser->errorCode;
}

struct UnknownEncoding
{
    char pad[0x170];
    int (*convert)(void *userData, const char *p);
    void *userData;
};

extern const unsigned char nmstrtPages[];
extern const unsigned int namingBitmap[];

// expat: isNmstrt for an unknown (user-converted) encoding.
// From src/ThirdParty_expat/0x00862EE0_unknown_isNmstrt.cpp
// FUNCTION: 0x00862EE0
int unknown_isNmstrt(const UnknownEncoding *enc, const char *p)
{
    int c = enc->convert(enc->userData, p);
    return (c & 0xffff0000) ? 0 : (namingBitmap[(nmstrtPages[c >> 8] << 3) + ((c & 0xff) >> 5)] & (1u << (c & 0x1f)));
}

// initScanContent: the namespace-aware tokenizer's first scanner for content;
// detects the encoding (initScan) with state 1. initScan (0x00863300) is
// file-local in the original unit (ptr/end/state arrive in registers), so its
// body is here.

extern int encodings;

typedef int(__cdecl *ScanFn)(const void *enc, const char *ptr, const char *end, const char **nextTokPtr);

// initScan: body from the original expat auto-detection of the document's
// encoding.
static int initScan(const int *encodingTable, const void *enc, int state, const char *ptr, const char *end,
                    const char **nextTokPtr)
{
    const char *e = (const char *)enc;
    const void **encPtr;
    if (ptr == end)
        return -4;
    encPtr = *(const void ***)(e + 0x4c);
    if (ptr + 1 == end)
    {
        switch (e[0x49])
        {
        case 3:
        case 4:
        case 5:
            return -1;
        }
        switch ((unsigned char)*ptr)
        {
        case 0xFE:
        case 0xFF:
        case 0xEF:
            if (e[0x49] == 0 && state == 1)
                break;
        case 0x00:
        case 0x3C:
            return -1;
        }
    }
    else
    {
        switch (((unsigned char)ptr[0] << 8) | (unsigned char)ptr[1])
        {
        case 0xFEFF:
            if (e[0x49] == 0 && state == 1)
                break;
            *nextTokPtr = ptr + 2;
            *encPtr = (const void *)encodingTable[4];
            return 14;
        case 0x3C00:
            if ((e[0x49] == 4 || e[0x49] == 3) && state == 1)
                break;
            *encPtr = (const void *)encodingTable[5];
            return ((ScanFn *)*encPtr)[state](*encPtr, ptr, end, nextTokPtr);
        case 0xFFFE:
            if (e[0x49] == 0 && state == 1)
                break;
            *nextTokPtr = ptr + 2;
            *encPtr = (const void *)encodingTable[5];
            return 14;
        case 0xEFBB:
            if (state == 1)
            {
                int k = e[0x49];
                if (k == 0 || k == 4 || k == 5 || k == 3)
                    break;
            }
            if (ptr + 2 == end)
                return -1;
            if ((unsigned char)ptr[2] == 0xBF)
            {
                *nextTokPtr = ptr + 3;
                *encPtr = (const void *)encodingTable[2];
                return 14;
            }
            break;
        default:
            if (ptr[0] == '\0')
            {
                if (state == 1 && e[0x49] == 5)
                    break;
                *encPtr = (const void *)encodingTable[4];
                return ((ScanFn *)*encPtr)[state](*encPtr, ptr, end, nextTokPtr);
            }
            else if (ptr[1] == '\0')
            {
                if (state == 1)
                    break;
                *encPtr = (const void *)encodingTable[5];
                return ((ScanFn *)*encPtr)[state](*encPtr, ptr, end, nextTokPtr);
            }
            break;
        }
    }
    *encPtr = (const void *)encodingTable[e[0x49]];
    return ((ScanFn *)*encPtr)[state](*encPtr, ptr, end, nextTokPtr);
}

// From src/ThirdParty_expat/0x00863550_initScanContent.cpp
// FUNCTION: 0x00863550
int __cdecl initScanContent(void *enc, void *ptr, void *end, void *nextTokPtr)
{
    return initScan(&encodings, enc, 1, (const char *)ptr, (const char *)end, (const char **)nextTokPtr);
}

// Candidate for 0x008636F0 initScanPrologNS (expat's initScan with the NS
// encoding table).

typedef int(__cdecl *ScanFn)(const void *enc, const char *ptr, const char *end, const char **nextTokPtr);

extern void *encodingsNS[];

#define IDX (*(char *)(enc + 0x49))

// initScan (0x00863300): body in this file, as the original's unit had it
// (registers for ptr, end, state).
static int initScan(void **encodingTable, const void *encv, int state, const char *ptr, const char *end,
                    const char **nextTokPtr)
{
    const char *enc = (const char *)encv;
    ScanFn **encPtr;
    ScanFn *e;
    if (ptr == end)
        return -4;
    encPtr = *(ScanFn ***)(enc + 0x4c);
    if (ptr + 1 == end)
    {
        unsigned int c = (unsigned char)*ptr;
        if ((unsigned char)(IDX - 3) > 2)
        {
            if (c < 0xf0)
            {
                if (c != 0xef)
                {
                    if (c == 0 || c == 0x3c)
                        return -1;
                    goto dflt;
                }
            }
            else if (c - 0xfe > 1)
                goto dflt;
            if (IDX == 0 && state == 1)
                goto dflt;
        }
        return -1;
    }
    else
    {
        unsigned char b0 = (unsigned char)ptr[0];
        unsigned char b1 = (unsigned char)ptr[1];
        unsigned int v = (b0 << 8) | b1;
        if (v < 0xff00)
        {
            if (v == 0xfeff)
            {
                if (IDX == 0 && state == 1)
                    goto dflt;
                *nextTokPtr = ptr + 2;
                *encPtr = (ScanFn *)encodingTable[4];
                return 14;
            }
            if (v == 0x3c00)
            {
                if ((IDX == 4 || IDX == 3) && state == 1)
                    goto dflt;
                e = (ScanFn *)encodingTable[5];
                *encPtr = e;
                return e[state](e, ptr, end, nextTokPtr);
            }
            if (v == 0xefbb)
            {
                if (state == 1 && IDX != 0 && IDX != 4 && IDX != 5 && IDX != 3)
                    goto dflt;
                if (ptr + 2 == end)
                    return -1;
                if ((unsigned char)ptr[2] == 0xbf)
                {
                    *nextTokPtr = ptr + 3;
                    *encPtr = (ScanFn *)encodingTable[2];
                    return 14;
                }
                goto dflt;
            }
        }
        else if (v == 0xfffe)
        {
            if (IDX == 0 && state == 1)
                goto dflt;
            *nextTokPtr = ptr + 2;
            *encPtr = (ScanFn *)encodingTable[5];
            return 14;
        }
        if (b0 == 0)
        {
            if (state == 1 && IDX == 5)
                goto dflt;
            e = (ScanFn *)encodingTable[4];
            *encPtr = e;
            return e[state](e, ptr, end, nextTokPtr);
        }
        else if (b1 == 0 && state != 1)
        {
            e = (ScanFn *)encodingTable[5];
            *encPtr = e;
            return e[state](e, ptr, end, nextTokPtr);
        }
    }
dflt:
    e = (ScanFn *)encodingTable[IDX];
    *encPtr = e;
    return e[state](e, ptr, end, nextTokPtr);
}

// From src/ThirdParty_expat/0x008636F0_initScanPrologNS.cpp
// FUNCTION: 0x008636F0
int __cdecl initScanPrologNS(void *enc, void *ptr, void *end, void *nextTokPtr)
{
    return initScan(encodingsNS, enc, 0, (const char *)ptr, (const char *)end, (const char **)nextTokPtr);
}

// expat xmltok.c: findEncodingNS (the namespace instance, xmltok_ns.c) with its
// static helpers streqci (0x008627F0) and getEncodingIndex (0x008632C0) in the
// same translation unit (their register conventions come from that).

extern void *encodingsNS[];

// Case-insensitive compare of s1 against an upper-case ASCII keyword.
static int streqci(const char *s1, const char *s2)
{
    for (;;)
    {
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
        "ISO-8859-1", "US-ASCII", "UTF-8", "UTF-16", "UTF-16BE", "UTF-16LE",
    };
    int i;
    if (name == 0)
        return -1;
    for (i = 0; i < (int)(sizeof(encodingNames) / sizeof(encodingNames[0])); i++)
    {
        if (streqci(name, encodingNames[i]))
            return i;
    }
    return -1;
}

// ENCODING fields used here: utf8Convert at +0x3c, minBytesPerChar at +0x44.
// From src/ThirdParty_expat/0x00863790_findEncodingNS.cpp
// FUNCTION: 0x00863790
void *__cdecl findEncodingNS(void *enc, const char *ptr, const char *end)
{
    typedef int(__cdecl * Utf8Convert)(void *, const char **, const char *, char **, const char *);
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

// Candidate for 0x00863870 XmlParseXmlDeclNS (expat xmltok_ns.c:
// XmlParseXmlDecl for the namespace-aware encodings). doParseXmlDecl
// (0x00862A70) and its helpers toAscii (0x00862840), isSpace (0x00862890),
// parsePseudoAttribute (0x008628D0) are static functions of the same
// translation unit (xmltok.c): their register conventions come from having
// their bodies here.

// xmltok_ns.c: NS(findEncoding) (0x00863790), its address is handed to
// doParseXmlDecl.
void *__cdecl findEncodingNS(void *enc, const char *ptr, const char *end);

typedef void *(__cdecl *EncodingFinder)(void *enc, const char *ptr, const char *end);

// ENCODING fields used here: nameMatchesAscii at +0x1c, utf8Convert at +0x3c,
// minBytesPerChar at +0x44.
static inline int minBytes(void *enc)
{
    return *(int *)((char *)enc + 0x44);
}

static inline int nameMatchesAscii(void *enc, const char *ptr1, const char *end1, const char *ptr2)
{
    typedef int(__cdecl * NameMatches)(void *, const char *, const char *, const char *);
    return (*(NameMatches *)((char *)enc + 0x1c))(enc, ptr1, end1, ptr2);
}

static inline int utf8Convert(void *enc, const char **fromP, const char *fromLim, char **toP, const char *toLim)
{
    typedef int(__cdecl * Utf8Convert)(void *, const char **, const char *, char **, const char *);
    return (*(Utf8Convert *)((char *)enc + 0x3c))(enc, fromP, fromLim, toP, toLim);
}

static int toAscii(void *enc, const char *ptr, const char *end)
{
    char buf[1];
    char *p = buf;
    utf8Convert(enc, &ptr, end, &p, p + 1);
    if (p == buf)
        return -1;
    else
        return buf[0];
}

static int isSpace(int c)
{
    switch (c)
    {
    case 0x20:
    case 0xD:
    case 0xA:
    case 0x9:
        return 1;
    }
    return 0;
}

static int parsePseudoAttribute(void *enc, const char *ptr, const char *end, const char **namePtr,
                                const char **nameEndPtr, const char **valPtr, const char **nextTokPtr)
{
    int c;
    char open;
    if (ptr == end)
    {
        *namePtr = 0;
        return 1;
    }
    if (!isSpace(toAscii(enc, ptr, end)))
    {
        *nextTokPtr = ptr;
        return 0;
    }
    do
    {
        ptr += minBytes(enc);
    } while (isSpace(toAscii(enc, ptr, end)));
    if (ptr == end)
    {
        *namePtr = 0;
        return 1;
    }
    *namePtr = ptr;
    for (;;)
    {
        c = toAscii(enc, ptr, end);
        if (c == -1)
        {
            *nextTokPtr = ptr;
            return 0;
        }
        if (c == 0x3d)
        {
            *nameEndPtr = ptr;
            break;
        }
        if (isSpace(c))
        {
            *nameEndPtr = ptr;
            do
            {
                ptr += minBytes(enc);
            } while (isSpace(c = toAscii(enc, ptr, end)));
            if (c != 0x3d)
            {
                *nextTokPtr = ptr;
                return 0;
            }
            break;
        }
        ptr += minBytes(enc);
    }
    if (ptr == *namePtr)
    {
        *nextTokPtr = ptr;
        return 0;
    }
    ptr += minBytes(enc);
    c = toAscii(enc, ptr, end);
    while (isSpace(c))
    {
        ptr += minBytes(enc);
        c = toAscii(enc, ptr, end);
    }
    if (c != 0x22 && c != 0x27)
    {
        *nextTokPtr = ptr;
        return 0;
    }
    open = (char)c;
    ptr += minBytes(enc);
    *valPtr = ptr;
    for (;; ptr += minBytes(enc))
    {
        c = toAscii(enc, ptr, end);
        if (c == open)
            break;
        if (!(0x61 <= c && c <= 0x7a) && !(0x41 <= c && c <= 0x5a) && !(0x30 <= c && c <= 0x39) && c != 0x2e &&
            c != 0x2d && c != 0x5f)
        {
            *nextTokPtr = ptr;
            return 0;
        }
    }
    *nextTokPtr = ptr + minBytes(enc);
    return 1;
}

static int doParseXmlDecl(EncodingFinder encodingFinder, int isGeneralTextEntity, void *enc, const char *ptr,
                          const char *end, const char **badPtr, const char **versionPtr, const char **versionEndPtr,
                          const char **encodingName, void **encoding, int *standalone)
{
    const char *val = 0;
    const char *name = 0;
    const char *nameEnd = 0;
    ptr += 5 * minBytes(enc);
    end -= 2 * minBytes(enc);
    if (!parsePseudoAttribute(enc, ptr, end, &name, &nameEnd, &val, &ptr) || !name)
    {
        *badPtr = ptr;
        return 0;
    }
    if (!nameMatchesAscii(enc, name, nameEnd, "version"))
    {
        if (!isGeneralTextEntity)
        {
            *badPtr = name;
            return 0;
        }
    }
    else
    {
        if (versionPtr)
            *versionPtr = val;
        if (versionEndPtr)
            *versionEndPtr = ptr;
        if (!parsePseudoAttribute(enc, ptr, end, &name, &nameEnd, &val, &ptr))
        {
            *badPtr = ptr;
            return 0;
        }
        if (!name)
        {
            if (isGeneralTextEntity)
            {
                *badPtr = ptr;
                return 0;
            }
            return 1;
        }
    }
    if (nameMatchesAscii(enc, name, nameEnd, "encoding"))
    {
        int c = toAscii(enc, val, end);
        if (!(0x61 <= c && c <= 0x7a) && !(0x41 <= c && c <= 0x5a))
        {
            *badPtr = val;
            return 0;
        }
        if (encodingName)
            *encodingName = val;
        if (encoding)
            *encoding = encodingFinder(enc, val, ptr - minBytes(enc));
        if (!parsePseudoAttribute(enc, ptr, end, &name, &nameEnd, &val, &ptr))
        {
            *badPtr = ptr;
            return 0;
        }
        if (!name)
            return 1;
    }
    if (!nameMatchesAscii(enc, name, nameEnd, "standalone") || isGeneralTextEntity)
    {
        *badPtr = name;
        return 0;
    }
    if (nameMatchesAscii(enc, val, ptr - minBytes(enc), "yes"))
    {
        if (standalone)
            *standalone = 1;
    }
    else if (nameMatchesAscii(enc, val, ptr - minBytes(enc), "no"))
    {
        if (standalone)
            *standalone = 0;
    }
    else
    {
        *badPtr = val;
        return 0;
    }
    while (isSpace(toAscii(enc, ptr, end)))
        ptr += minBytes(enc);
    if (ptr != end)
    {
        *badPtr = ptr;
        return 0;
    }
    return 1;
}

// From src/ThirdParty_expat/0x00863870_XmlParseXmlDeclNS.cpp
// FUNCTION: 0x00863870
int __cdecl XmlParseXmlDeclNS(int isGeneralTextEntity, void *enc, const char *ptr, const char *end, const char **badPtr,
                              const char **versionPtr, const char **versionEndPtr, const char **encodingName,
                              void **namedEncodingPtr, int *standalonePtr)
{
    return doParseXmlDecl(findEncodingNS, isGeneralTextEntity, enc, ptr, end, badPtr, versionPtr, versionEndPtr,
                          encodingName, namedEncodingPtr, standalonePtr);
}
