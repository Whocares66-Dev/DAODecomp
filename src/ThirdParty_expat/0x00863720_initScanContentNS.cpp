// initScanContentNS: the namespace-aware tokenizer's first scanner for content;
// detects the encoding (initScan) with state 1. initScan (0x00863300) is
// file-local in the original unit (ptr/end/state arrive in registers), so its
// body is here.

extern int encodingsNS;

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

// FUNCTION: 0x00863720
int __cdecl initScanContentNS(void *enc, void *ptr, void *end, void *nextTokPtr)
{
    return initScan(&encodingsNS, enc, 1, (const char *)ptr, (const char *)end, (const char **)nextTokPtr);
}
