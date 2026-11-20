#include <string.h>
namespace GMemory { void* __stdcall Alloc(unsigned); void* __stdcall Realloc(void*, unsigned); void __stdcall Free(void*); }

// Resizes the buffer according to its encoded capacity flags.
// FUNCTION: 0x009104C0
void __fastcall FUN_009104C0(void** self, void*, unsigned size) {
    unsigned v = ((unsigned*)self)[2];
    unsigned flags = v >> 30;
    if (!flags || (!((unsigned char)(flags >> 1) & 1) || size >= (v & 0x3fffffff)) && (!(flags & 1) || size)) {
        ((unsigned*)self)[2] = (v & 0xc0000000) | size;
        void* p = self[0];
        if (!size) {
            if (p) GMemory::Free(p);
            self[0] = 0;
        } else if (p) {
            self[0] = GMemory::Realloc(p, size);
        } else {
            self[0] = GMemory::Alloc(size);
            memset(self[0], 0, size);
        }
    }
}





