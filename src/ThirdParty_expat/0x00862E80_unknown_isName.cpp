extern unsigned char namePages[];
extern unsigned int DAT_00B2BE70[];
typedef int(__cdecl *Convert)(void *, void *);

// Tests whether the converted character belongs to the name character table.
// FUNCTION: 0x00862E80
int __cdecl unknown_isName(void *enc, void *p)
{
    int c = (*(Convert *)((char *)enc + 0x170))(*(void **)((char *)enc + 0x174), p);
    if (c & 0xffff0000)
        return 0;
    return DAT_00B2BE70[namePages[c >> 8] * 8 + ((c >> 5) & 7)] & (1 << (c & 31));
}
