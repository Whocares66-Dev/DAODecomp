// Reads three packed values (bytes, words or dwords by a tag in the first byte) from the cursor at +4.
struct GFx_PackedReader {
    int unk0;
    unsigned char* data;
    void FUN_00946C10(unsigned* a, unsigned* b, unsigned* c);
};

// FUNCTION: 0x00946C10
void GFx_PackedReader::FUN_00946C10(unsigned* a, unsigned* b, unsigned* c)
{
    unsigned char* p = data;
    unsigned char t = *p;
    if ((t & 1) == 0 && (t & 6) != 2) {
        if ((t & 7) != 0) {
            if ((t & 6) == 4) {
                unsigned short* w = (unsigned short*)((unsigned)(p + 2) & ~1u);
                *a = *w++;
                *b = *w++;
                *c = *w;
                return;
            }
            unsigned* d = (unsigned*)((unsigned)(p + 4) & ~3u);
            *a = *d++;
            *b = *d++;
            *c = *d;
        }
    } else {
        *a = *++p;
        *b = *++p;
        *c = *++p;
    }
}
