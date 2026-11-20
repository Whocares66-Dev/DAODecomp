// Candidate for 0x00972B60 FUN_00972B60. Check: python tools/daocheck.py <this file>

// Scaleform GMemory: static Free (stdcall, one pointer argument).
struct GMemory {
    static void __stdcall Free(void* ptr);
};

// Frees the chain of blocks linked through +0x9ec, starting at self[0], then resets the four words.
// (Owner class unknown: the function takes its object in ecx, so it is a __fastcall helper.)
// FUNCTION: 0x00972B60
void __fastcall FUN_00972B60(unsigned* self) {
    void* ptr = (void*)self[0];
    while (ptr != 0) {
        void* next = *(void**)((char*)ptr + 0x9ec);
        GMemory::Free(ptr);
        ptr = next;
    }
    self[0] = 0;
    self[1] = 0;
    self[2] = 0x7f;
    self[3] = 0;
}
