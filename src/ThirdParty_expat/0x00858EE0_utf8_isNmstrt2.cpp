// Candidate for 0x00858EE0 utf8_isNmstrt2. Check: python tools/daocheck.py
// <this file>

// Expat's 2-byte UTF-8 name-start test: a page table indexed by the lead byte,
// then a bitmap word selected by the two bytes and tested with the second
// byte's low 5 bits.
extern unsigned char nmstrtPages[];
extern unsigned int DAT_00B2BE70[];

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
