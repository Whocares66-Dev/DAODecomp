// 0x008E0E8B memmove_s; the original calls it with four stack arguments.
int __cdecl memmove_s(void *dst, size_t dstSize, const void *src, size_t count);

// Moves a range of 4-byte elements to the tail of a buffer.
// FUNCTION: 0x00897740
void *FUN_00897740(const int *first, const int *last, int *end)
{
    int count = (int)(last - first);
    int *dst = end - count;
    if (count > 0)
        memmove_s(dst, count * 4, first, count * 4);
    return dst;
}
