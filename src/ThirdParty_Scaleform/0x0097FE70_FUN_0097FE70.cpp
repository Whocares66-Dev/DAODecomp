#include <string.h>
class ScaleformFreeList {
public:
    void* FUN_0097FE10(unsigned int size);
    void* FUN_0097FE70(const void* src, unsigned int size);
};
// Copies bytes into an allocated buffer and appends a terminator.
// FUNCTION: 0x0097FE70
void* ScaleformFreeList::FUN_0097FE70(const void* src, unsigned int size)
{
    char* dst = (char*)FUN_0097FE10(size);
    if (dst) {
        memcpy(dst, src, size);
        dst[size] = 0;
    }
    return dst;
}
