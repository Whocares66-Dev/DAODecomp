// Candidate for 0x00863750 XmlInitEncodingNS. Check: python
// tools/job_daocheck.py <this file>

// Scanners and position updater of the same translation unit (their addresses
// are stored into the struct).
void __cdecl initScanPrologNS(void *enc, void *ptr, void *end, void *nextTok);
void __cdecl initScanContentNS(void *enc, void *ptr, void *end, void *nextTok);
void __cdecl initUpdatePosition(void *enc, void *ptr, void *end, void *pos);

// getEncodingIndex (0x008632C0): body in this file, as the original's unit had
// it (register argument in edi).
static int getEncodingIndex(const char *name)
{
    static const char *const encodingNames[] = {"NONE",     "UTF-8",    "UTF-16",  "ISO-8859-1",
                                                "US-ASCII", "UTF-16BE", "UTF-16LE"};
    int i;
    int j;
    if (name == 0)
        return 0;
    for (i = 0; i < 7; i++)
    {
        for (j = 0;; j++)
        {
            char c = name[j];
            char d = encodingNames[i][j];
            if (c != d)
                break;
            if (c == 0)
                return i;
        }
    }
    return -1;
}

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
