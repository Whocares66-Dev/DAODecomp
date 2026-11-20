#include <string.h>
struct FUN_0041FB90 {
    char pad0[0x0c];
    char* data;
    unsigned length;
    unsigned count;
    char pad1[0x18];
    char* chunkBegin;
    char* chunkEnd;
    char* Copy(char* destination, int ignored);
    __forceinline unsigned GetSize() { if (count == 0) return length; return count; }
    __forceinline bool HasChunks() { return chunkBegin != 0 && chunkBegin != chunkEnd; }
    char* FUN_0041FBE0(char* destination, unsigned size);
};

// Copies the buffer or delegates to the chunked copy routine.
// FUNCTION: 0x0041FBE0
char* FUN_0041FB90::FUN_0041FBE0(char* destination, unsigned size) {
    unsigned n = GetSize();
    if (destination == 0 || size < n)
        return 0;
    if (!HasChunks())
        return (char*)memcpy(destination, data, n);
    return Copy(destination, size);
}
