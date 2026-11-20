struct GMemory { static void* __stdcall Alloc(unsigned size); };
struct FUN_00917220 {
    unsigned char* current;
    unsigned remaining;
    unsigned* head;
    unsigned* Add(unsigned size);
    void* FUN_00917640(unsigned size);
};
// Allocates space from a linked block, or a separate block for large requests.
// FUNCTION: 0x00917640
void* FUN_00917220::FUN_00917640(unsigned size) {
    if (size > 0xffa) return Add(size);
    if (size > remaining) {
        unsigned* p = (unsigned*)GMemory::Alloc(0x1ff8);
        if (!p) return 0;
        *p = (unsigned)head;
        head = p;
        current = (unsigned char*)(p + 1);
        remaining = 0x1ff4;
    }
    unsigned char* result = current;
    remaining -= size;
    current += size;
    return result;
}
