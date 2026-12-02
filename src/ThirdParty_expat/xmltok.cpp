// Candidate for 0x008528C0 XML_GetSpecifiedAttributeCount. Check: python
// tools/daocheck.py <this file> Put the declarations it needs above (classes,
// callees, globals), then the function.

struct XML_Parser
{
    char pad[0x17c];
    int specifiedAttributeCount;
};


struct XML_ParserStruct
{
    int pad[15];
    void *characterDataHandler;
};



struct Parser
{
    char pad[0x118];
    int(__cdecl *processor)(Parser *, const char *, const char *, const char **);
};
int __fastcall initializeEncoding(Parser *);
int __cdecl prologProcessor(Parser *, const char *, const char *, const char **);


extern unsigned char namePages[];
extern unsigned int DAT_00B2BE70[];

// From src/ThirdParty_expat/0x00858E50_utf8_isName2.cpp
// FUNCTION: 0x00858E50
int __cdecl utf8_isName2(void *enc, const char *p)
{
    return DAT_00B2BE70[(((unsigned char)p[1] >> 5 & 1) +
                         (((unsigned char)p[0] & 3) + namePages[((unsigned char)p[0] >> 2) & 7] * 4) * 2)] &
           (1 << ((unsigned char)p[1] & 0x1f));
}

extern unsigned char namePages[];
extern unsigned int DAT_00B2BE70[];

// From src/ThirdParty_expat/0x00858E90_utf8_isName3.cpp
// FUNCTION: 0x00858E90
int __cdecl utf8_isName3(void *enc, const char *p)
{
    return DAT_00B2BE70[(
               ((unsigned char)p[2] >> 5 & 1) +
               (((unsigned char)p[1] & 3) +
                (unsigned int)namePages[((unsigned char)p[1] >> 2 & 0xf) + ((unsigned char)*p & 0xf) * 0x10] * 4) *
                   2)] &
           (1 << ((unsigned char)p[2] & 0x1f));
}

// Candidate for 0x00858EE0 utf8_isNmstrt2. Check: python tools/daocheck.py
// <this file>

// Expat's 2-byte UTF-8 name-start test: a page table indexed by the lead byte,
// then a bitmap word selected by the two bytes and tested with the second
// byte's low 5 bits.
extern unsigned char nmstrtPages[];
extern unsigned int DAT_00B2BE70[];

// From src/ThirdParty_expat/0x00858EE0_utf8_isNmstrt2.cpp
// FUNCTION: 0x00858EE0
int __cdecl utf8_isNmstrt2(void *enc, const char *p)
{
    unsigned int idx = ((unsigned char)p[0] >> 2) & 7;
    unsigned int page = nmstrtPages[idx];
    unsigned int sel = ((unsigned char)p[0] & 3) + page * 4;
    sel = ((((unsigned char)p[1]) >> 5) & 1) + sel * 2;
    unsigned int word = DAT_00B2BE70[sel];
    return word & (1u << ((unsigned char)p[1] & 0x1f));
}

extern unsigned char nmstrtPages[];
extern unsigned int DAT_00B2BE70[];

// From src/ThirdParty_expat/0x00858F20_utf8_isNmstrt3.cpp
// FUNCTION: 0x00858F20
int __cdecl utf8_isNmstrt3(void *enc, const char *p)
{
    const unsigned char *bytes = (const unsigned char *)p;
    return DAT_00B2BE70[(
               ((bytes[2] >> 5 & 1) +
                (((bytes[1] & 3) + nmstrtPages[((bytes[1] >> 2) & 0xf) + (bytes[0] & 0xf) * 0x10] * 4) * 2)))] &
           (1 << (bytes[2] & 0x1f));
}

// Candidate for 0x00862830 initUpdatePosition. Check: python tools/daocheck.py
// <this file> Put the declarations it needs above (classes, callees, globals),
// then the function.

void __cdecl normal_updatePosition(void *enc, void *ptr, void *end, void *pos);

// From src/ThirdParty_expat/0x00862830_initUpdatePosition.cpp
// FUNCTION: 0x00862830
void __cdecl initUpdatePosition(void *enc, void *ptr, void *end, void *pos)
{
    enc = (void *)0x00B2C6E0;
    normal_updatePosition(enc, ptr, end, pos);
}

// expat xmltok: size of the unknown_encoding structure (0x778 bytes).
// From src/ThirdParty_expat/0x00862E70_XmlSizeOfUnknownEncoding.cpp
// FUNCTION: 0x00862E70
int XmlSizeOfUnknownEncoding(void)
{
    return 0x778;
}

extern unsigned char namePages[];
extern unsigned int DAT_00B2BE70[];
typedef int(__cdecl *Convert)(void *, void *);

// Tests whether the converted character belongs to the name character table.
// From src/ThirdParty_expat/0x00862E80_unknown_isName.cpp
// FUNCTION: 0x00862E80
int __cdecl unknown_isName(void *enc, void *p)
{
    int c = (*(Convert *)((char *)enc + 0x170))(*(void **)((char *)enc + 0x174), p);
    if (c & 0xffff0000)
        return 0;
    return DAT_00B2BE70[namePages[c >> 8] * 8 + ((c >> 5) & 7)] & (1 << (c & 31));
}

struct ENCODING;
extern const ENCODING internal_little2_encoding;

// From src/ThirdParty_expat/0x00863510_XmlGetUtf16InternalEncoding.cpp
// FUNCTION: 0x00863510
const ENCODING *XmlGetUtf16InternalEncoding(void)
{
    return &internal_little2_encoding;
}

// Candidate for 0x008636F0 initScanProlog (expat's initScan with the NS
// encoding table).

typedef int(__cdecl *ScanFn)(const void *enc, const char *ptr, const char *end, const char **nextTokPtr);

extern void *encodings[];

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

// From src/ThirdParty_expat/0x00863520_initScanProlog.cpp
// FUNCTION: 0x00863520
int __cdecl initScanProlog(void *enc, void *ptr, void *end, void *nextTokPtr)
{
    return initScan(encodings, enc, 0, (const char *)ptr, (const char *)end, (const char **)nextTokPtr);
}

// expat xmltok.c: findEncoding (the non-namespace instance) with its static
// helpers streqci (0x008627F0) and getEncodingIndex (0x008632C0) in the same
// translation unit (their register conventions come from that).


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
// From src/ThirdParty_expat/0x008635C0_findEncoding.cpp
// FUNCTION: 0x008635C0
void *__cdecl findEncoding(void *enc, const char *ptr, const char *end)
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
    return encodings[i];
}

// Candidate for 0x00863870 XmlParseXmlDecl (expat xmltok_ns.c: XmlParseXmlDecl
// for the namespace-aware encodings). doParseXmlDecl (0x00862A70) and its
// helpers toAscii (0x00862840), isSpace (0x00862890), parsePseudoAttribute
// (0x008628D0) are static functions of the same translation unit (xmltok.c):
// their register conventions come from having their bodies here.

// xmltok_ns.c: NS(findEncoding) (0x00863790), its address is handed to
// doParseXmlDecl.
void *__cdecl findEncoding(void *enc, const char *ptr, const char *end);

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

// From src/ThirdParty_expat/0x008636A0_XmlParseXmlDecl.cpp
// FUNCTION: 0x008636A0
int __cdecl XmlParseXmlDecl(int isGeneralTextEntity, void *enc, const char *ptr, const char *end, const char **badPtr,
                            const char **versionPtr, const char **versionEndPtr, const char **encodingName,
                            void **namedEncodingPtr, int *standalonePtr)
{
    return doParseXmlDecl(findEncoding, isGeneralTextEntity, enc, ptr, end, badPtr, versionPtr, versionEndPtr,
                          encodingName, namedEncodingPtr, standalonePtr);
}

struct ENCODING;
extern const ENCODING internal_little2_encoding_ns;

// From src/ThirdParty_expat/0x008636E0_XmlGetUtf16InternalEncodingNS.cpp
// FUNCTION: 0x008636E0
const ENCODING *XmlGetUtf16InternalEncodingNS(void)
{
    return &internal_little2_encoding_ns;
}

// initScanContentNS: the namespace-aware tokenizer's first scanner for content;
// detects the encoding (initScan) with state 1. initScan (0x00863300) is
// file-local in the original unit (ptr/end/state arrive in registers), so its
// body is here.

extern void *encodingsNS[];



// From src/ThirdParty_expat/0x00863720_initScanContentNS.cpp
// FUNCTION: 0x00863720
int __cdecl initScanContentNS(void *enc, void *ptr, void *end, void *nextTokPtr)
{
    return initScan(encodingsNS, enc, 1, (const char *)ptr, (const char *)end, (const char **)nextTokPtr);
}


struct UnknownEncoding
{
    char pad[0x170];
    int (*convert)(void *userData, const char *p);
    void *userData;
};

extern unsigned char nmstrtPages[];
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




// From src/ThirdParty_expat/0x00863550_initScanContent.cpp
// FUNCTION: 0x00863550
int __cdecl initScanContent(void *enc, void *ptr, void *end, void *nextTokPtr)
{
    return initScan(encodings, enc, 1, (const char *)ptr, (const char *)end, (const char **)nextTokPtr);
}

// Candidate for 0x008636F0 initScanPrologNS (expat's initScan with the NS
// encoding table).



#define IDX (*(char *)(enc + 0x49))


// From src/ThirdParty_expat/0x008636F0_initScanPrologNS.cpp
// FUNCTION: 0x008636F0
int __cdecl initScanPrologNS(void *enc, void *ptr, void *end, void *nextTokPtr)
{
    return initScan(encodingsNS, enc, 0, (const char *)ptr, (const char *)end, (const char **)nextTokPtr);
}

// expat xmltok.c: findEncodingNS (the namespace instance, xmltok_ns.c) with its
// static helpers streqci (0x008627F0) and getEncodingIndex (0x008632C0) in the
// same translation unit (their register conventions come from that).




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








// From src/ThirdParty_expat/0x00863870_XmlParseXmlDeclNS.cpp
// FUNCTION: 0x00863870
int __cdecl XmlParseXmlDeclNS(int isGeneralTextEntity, void *enc, const char *ptr, const char *end, const char **badPtr,
                              const char **versionPtr, const char **versionEndPtr, const char **encodingName,
                              void **namedEncodingPtr, int *standalonePtr)
{
    return doParseXmlDecl(findEncodingNS, isGeneralTextEntity, enc, ptr, end, badPtr, versionPtr, versionEndPtr,
                          encodingName, namedEncodingPtr, standalonePtr);
}

// Candidate for 0x00863580 XmlInitEncoding. Check: python tools/job_daocheck.py
// <this file>

// Scanners and position updater of the same translation unit (their addresses
// are stored into the struct).
void __cdecl initUpdatePosition(void *enc, void *ptr, void *end, void *pos);


// From src/ThirdParty_expat/0x00863580_XmlInitEncoding.cpp
// FUNCTION: 0x00863580
int __cdecl XmlInitEncoding(void *p, void *encPtr, void *name)
{
    int i = getEncodingIndex((const char *)name);
    if (i == -1)
        return 0;
    *(unsigned char *)((char *)p + 0x49) = (unsigned char)i;
    *(void **)((char *)p + 0x4c) = encPtr;
    *(void **)((char *)p + 0x00) = (void *)initScanProlog;
    *(void **)((char *)p + 0x04) = (void *)initScanContent;
    *(void **)((char *)p + 0x34) = (void *)initUpdatePosition;
    *(void **)encPtr = p;
    return 1;
}

// Candidate for 0x00863750 XmlInitEncodingNS. Check: python
// tools/job_daocheck.py <this file>

// Scanners and position updater of the same translation unit (their addresses
// are stored into the struct).

// From src/ThirdParty_expat/0x00863750_XmlInitEncodingNS.cpp
// FUNCTION: 0x00863750
int __cdecl XmlInitEncodingNS(void *p, void *encPtr, void *name)
{
    int i = getEncodingIndex((const char *)name);
    if (i == -1)
        return 0;
    *(unsigned char *)((char *)p + 0x49) = (unsigned char)i;
    *(void **)((char *)p + 0x4c) = encPtr;
    *(void **)((char *)p + 0x00) = (void *)initScanPrologNS;
    *(void **)((char *)p + 0x04) = (void *)initScanContentNS;
    *(void **)((char *)p + 0x34) = (void *)initUpdatePosition;
    *(void **)encPtr = p;
    return 1;
}
