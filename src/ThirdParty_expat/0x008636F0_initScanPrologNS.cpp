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

// FUNCTION: 0x008636F0
int __cdecl initScanPrologNS(void *enc, void *ptr, void *end, void *nextTokPtr)
{
    return initScan(encodingsNS, enc, 0, (const char *)ptr, (const char *)end, (const char **)nextTokPtr);
}
