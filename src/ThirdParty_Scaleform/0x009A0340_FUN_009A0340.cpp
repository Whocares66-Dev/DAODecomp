#include <string.h>
// Compares the stored length-prefixed data with another block.
// FUNCTION: 0x009A0340
bool __fastcall FUN_009A0340(void* self, void*, unsigned int* other) {
    unsigned int* p = *(unsigned int**)((char*)self + 0x10);
    if (p == other) return true;
    if (!p || !other || *p != *other) return false;
    return memcmp(p + 1, other + 1, *p * 4) == 0;
}
