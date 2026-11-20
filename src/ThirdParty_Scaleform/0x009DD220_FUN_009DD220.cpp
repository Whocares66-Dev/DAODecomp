namespace GMemory { void* __stdcall Alloc(unsigned int size); }
struct Allocator { void* first; void* current; unsigned count; void* freeList; void* Get(); };
// Returns one 0x24-byte item from the current block, recycled list, or a new block.
// FUNCTION: 0x009DD220
void* Allocator::Get() {
    void* item = freeList;
    if (item) { freeList = *(void**)((char*)item + 0x10); return item; }
    if (count < 0x7f) { void* base = current; return (char*)base + count++ * 0x24; }
    void* block = GMemory::Alloc(0x11e0);
    *(void**)((char*)block + 0x11dc) = 0;
    if (current) {
        *(void**)((char*)current + 0x11dc) = block;
        current = block;
        *(volatile unsigned*)&count = 1;
        return block;
    }
    first = block; current = block; *(volatile unsigned*)&count = 1; return block;
}
