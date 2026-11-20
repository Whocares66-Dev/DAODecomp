namespace GMemory { void __stdcall Free(void*); }
struct FUN_0090F140 { void* ptr; int unk4; void* sentinel; void Clear(); };
// FUNCTION: 0x0090F140
void FUN_0090F140::Clear() {
    void* ptr = this->ptr;
    if (ptr != this->sentinel && ptr != 0) GMemory::Free(ptr);
}
