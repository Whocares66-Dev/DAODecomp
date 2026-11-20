struct GMemory { static void __stdcall Free(void* ptr); };
struct FUN_009D0C90 {
    virtual void Dispose();
    volatile int unk04;
    int unk08;
    void** unk0C;
};
// Frees the entries in a counted pointer array, then frees its backing allocation.
// FUNCTION: 0x009D0C90
void FUN_009D0C90::Dispose() {
    int count = unk04;
    if (count != 0) {
        void** p = unk0C + count - 1;
        do {
            --unk04;
            if (*p != 0) GMemory::Free(*p);
            --p;
            count = unk04;
        } while (count != 0);
        --unk04;
        void** data = unk0C;
        if (data != 0) GMemory::Free(data);
    }
}
