class GMemory { public: static void __stdcall Free(void*); };
__forceinline bool CanRelease(unsigned v, unsigned mode) {
    if (mode) {
        if ((unsigned char)(mode >> 1) & 1) {
            if ((v & 0x3fffffff) > 0) return false;
        }
        if (mode & 1) return false;
    }
    return true;
}
// Clears four allocation records and frees their storage.
// FUNCTION: 0x0096FA10
void __fastcall FUN_0096FA10(char* self) {
    int i = 3;
    unsigned* p = (unsigned*)(self + 0xc4);
    do {
        unsigned v = p[-10];
        p -= 10;
        unsigned mode = v >> 30;
        p[-1] = 0;
        if (CanRelease(v, mode)) {
            p[0] = v & 0xc0000000;
            if (p[-2]) GMemory::Free((void*)p[-2]);
            p[-2] = 0;
        } else {
            if (p[-2]) GMemory::Free((void*)p[-2]);
        }
    } while (--i >= 0);
}
