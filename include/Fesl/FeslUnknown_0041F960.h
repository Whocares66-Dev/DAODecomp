#pragma once

#include <stddef.h>

namespace Fesl {

// The tag buffer has no vptr. 0x00424F10 allocates a 0x40-byte header plus its text.
class FeslUnknown_0041F960 {
public:
    FeslUnknown_0041F960& operator=(const FeslUnknown_0041F960& other); // 0x0041F8D0
    void FUN_0041F960(); // 0x0041F960
    void FUN_0041FA20(size_t size); // 0x0041FA20
    void FUN_0041FB30(); // 0x0041FB30
    char* FUN_0041FB90(char* destination, int unused); // 0x0041FB90
    char* FUN_0041FBE0(char* destination, unsigned size); // 0x0041FBE0
    unsigned char* FUN_0041FC40(const char* key); // 0x0041FC40
    unsigned char FUN_0041FC90(unsigned char* key); // 0x0041FC90
    bool FUN_0041FDE0(const char* key, unsigned char* out, int size); // 0x0041FDE0
    void FUN_0041FE20(); // 0x0041FE20
    bool FUN_004202F0(const char* key, void* out, int size); // 0x004202F0

    __int64 FUN_00424630(const char* key, __int64 fallback); // 0x00424630

private:
    struct Chunk {
        unsigned size;
        unsigned used;
        Chunk* next;
        bool RemoveFromChain(FeslUnknown_0041F960* owner, unsigned char* key);
    };

    bool HasChunks() const;
    unsigned GetSize() const;

    int unk00, unk04;
    short unk08;
    char pad0A[2];
    char* data;
    unsigned capacity;
    unsigned length;
    int unk18, unk1C;
    int status;
    int unk24, unk28;
    char unk2C;
    char pad2D[3];
    Chunk* first;
    Chunk* last;
    int chunkCount;
    bool ownsChunks;
};

typedef char FeslUnknown_0041F960_size[sizeof(FeslUnknown_0041F960) == 0x40 ? 1 : -1];

} // namespace Fesl
