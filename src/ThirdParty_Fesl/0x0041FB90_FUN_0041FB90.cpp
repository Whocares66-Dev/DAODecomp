#include <string.h>
struct Chunk { int unk0; unsigned unk4; Chunk* unk8; char unkC[1]; };
struct FUN_0041FB90 { char pad0[0x30]; Chunk* unk30; char* Copy(char* destination, int ignored); };
// Copies each linked chunk into the destination buffer.
// FUNCTION: 0x0041FB90
char* FUN_0041FB90::Copy(char* destination, int ignored) {
    Chunk* chunk = unk30;
    unsigned offset = 0;
    while (chunk) {
        Chunk* next = chunk->unk8;
        memcpy(destination + offset, chunk->unkC, chunk->unk4);
        offset += chunk->unk4;
        chunk = next;
    }
    return destination;
}
