#include <string.h>
struct FUN_0098C2F0_this {
    int* data;
    unsigned size;
    void FUN_0098C1B0(unsigned);
    void FUN_0098C2F0(unsigned index, int* value);
};

// FUNCTION: 0x0098C2F0
void FUN_0098C2F0_this::FUN_0098C2F0(unsigned index, int* value) {
    FUN_0098C1B0(size + 1);
    if (index < size - 1) {
        int* src = data + index;
        memmove(src + 1, src, (size - index) * 4 - 4);
    }
    int* dst = data + index;
    if (dst != 0) {
        *dst = *value;
        *value = 0;
    }
}
