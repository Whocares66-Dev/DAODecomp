#include <string.h>
// Copies three bounded strings and a trailing flag.
// FUNCTION: 0x004311F0
void* __fastcall FUN_004311F0(char* self, void*, const char* other) {
    const char* src = other + 4;
    char* dst = self + 4;
    if (src == 0) *dst = 0; else strncpy(dst, src, 0x80);
    src = other + 0x84;
    dst = self + 0x84;
    if (src == 0) *dst = 0; else strncpy(dst, src, 0x20);
    src = other + 0xa4;
    dst = self + 0xa4;
    if (src == 0) *dst = 0; else strncpy(dst, src, 0x400);
    self[0x4a4] = other[0x4a4];
    return self;
}
