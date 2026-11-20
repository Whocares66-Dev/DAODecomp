// Stand-in for the record array (data pointer at +0, count at +4, 16-byte records).
struct Block16 {
    int* data;
    unsigned int count;
    void FUN_0095CEE0(unsigned int n);
    void FUN_0095D130(Block16* src);
};

// Resizes this to src's count, then copies src's 16-byte records into this.
// FUNCTION: 0x0095D130
void Block16::FUN_0095D130(Block16* src) {
    FUN_0095CEE0(src->count);
    unsigned int i = 0;
    if (count > 0) {
        int off = 0;
        do {
            int* s = (int*)((char*)src->data + off);
            int* t = (int*)((char*)data + off);
            t[0] = s[0];
            t[1] = s[1];
            t[2] = s[2];
            i++;
            t[3] = s[3];
            off += 16;
        } while (i < count);
    }
}
