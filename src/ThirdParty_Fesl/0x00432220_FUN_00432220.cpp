#include <string.h>

typedef struct {
    int unk0, unk4;
    char unk8[0x400];
    char unk408[0x40];
    char unk448, unk449;
    char unk44A[16];
    void* FUN_00432220(const void* input);
} Record;

// Copies the record fields and its two bounded strings.
// FUNCTION: 0x00432220
void* Record::FUN_00432220(const void* input) {
    const Record& other = *(const Record*)input;
    unk0 = other.unk0;
    unk4 = other.unk4;
    const char* src = other.unk8;
    char* dst = unk8;
    if (!src) *dst = 0; else strncpy(dst, src, 0x400);
    src += 0x400;
    dst += 0x400;
    if (!src) *dst = 0; else strncpy(dst, src, 0x40);
    unk448 = other.unk448;
    unk449 = other.unk449;
    for (int i = 0; i < 16; ++i) unk44A[i] = other.unk44A[i];
    return this;
}
