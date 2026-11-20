#include <string.h>
struct Buffer {
    unsigned index;
    unsigned capacity;
    int unk08;
    unsigned char** chunks;
    void FUN_009E4AF0(unsigned);
    void FUN_009E5E90(const void*);
};
// FUNCTION: 0x009E5E90
void Buffer::FUN_009E5E90(const void* value)
{
    unsigned i = index >> 4;
    if (i >= capacity)
        FUN_009E4AF0(i);
    unsigned char* dst = chunks[i] + (index & 15) * 28;
    memcpy(dst, value, 28);
    ++index;
}
