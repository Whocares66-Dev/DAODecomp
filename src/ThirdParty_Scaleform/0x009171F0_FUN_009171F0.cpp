namespace GMemory { void __stdcall Free(void*); }
struct FUN_009171F0_Class { int pad[2]; void* unk08; void Clear(); };
// FUNCTION: 0x009171F0
void FUN_009171F0_Class::Clear() {
    while (unk08) {
        void* next = *(void**)unk08;
        GMemory::Free(unk08);
        unk08 = next;
    }
}
