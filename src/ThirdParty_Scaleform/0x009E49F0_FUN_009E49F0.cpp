#include <string.h>
namespace GMemory { void* __stdcall Alloc(unsigned int); void __stdcall Free(void*); }
// Copies the contents of a 12-byte-element array.
// FUNCTION: 0x009E49F0
unsigned* __fastcall FUN_009E49F0(unsigned* self, void*, const unsigned* other) {
    if (other != self) {
        unsigned capacity = other[1];
        self[0] = 0;
        if (capacity > self[1]) {
            if (self[2]) GMemory::Free((void*)self[2]);
            self[1] = capacity;
            self[2] = (unsigned)(capacity ? GMemory::Alloc(capacity * 12) : 0);
        }
        self[0] = other[0];
        if (self[0]) memcpy((void*)self[2], (void*)other[2], self[0] * 12);
    }
    return self;
}
