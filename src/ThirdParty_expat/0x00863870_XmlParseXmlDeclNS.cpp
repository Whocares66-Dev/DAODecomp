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

// FUNCTION: 0x00863870
int __cdecl XmlParseXmlDeclNS(int isGeneralTextEntity, void *enc, const char *ptr, const char *end, const char **badPtr,
                              const char **versionPtr, const char **versionEndPtr, const char **encodingName,
                              void **namedEncodingPtr, int *standalonePtr)
{
    return doParseXmlDecl(findEncodingNS, isGeneralTextEntity, enc, ptr, end, badPtr, versionPtr, versionEndPtr,
                          encodingName, namedEncodingPtr, standalonePtr);
}
