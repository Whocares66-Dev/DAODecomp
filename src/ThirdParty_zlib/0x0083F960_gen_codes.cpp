// zlib trees.c: assigns the canonical Huffman codes of a tree from its
// bit-length counts. The tree is an array of {Code, Len} pairs of 16-bit values
// (zlib's ct_data), indexed here as ush.
typedef unsigned short ush;

#define MAX_BITS 15

static unsigned bi_reverse(unsigned code, int len)
{
    unsigned res = 0;
    do
    {
        res |= code & 1;
        code >>= 1, res <<= 1;
    } while (--len > 0);
    return res >> 1;
}

// FUNCTION: 0x0083F960
static void gen_codes(ush *tree, int max_code, ush *bl_count)
{
    ush next_code[MAX_BITS + 1];
    ush code = 0;
    int bits;
    int n;

    for (bits = 1; bits <= MAX_BITS; bits++)
    {
        next_code[bits] = code = (ush)((code + bl_count[bits - 1]) << 1);
    }
    for (n = 0; n <= max_code; n++)
    {
        int len = tree[n * 2 + 1];
        if (len == 0)
            continue;
        tree[n * 2] = (ush)bi_reverse(next_code[len]++, len);
    }
}

void build_tree_caller(ush *tree, int max_code, ush *bl_count)
{
    gen_codes(tree, max_code, bl_count);
}
