namespace GMemory { void* __stdcall Alloc(unsigned int size); }

struct Pool {
    void* first;
    void* blocks;
    unsigned int used;
    void* freeList;
};

// Pops a free slot, advances through the current block, or allocates a new block.
// FUNCTION: 0x00972AF0
void* __fastcall FUN_00972AF0(Pool* pool)
{
    void* result = pool->freeList;
    if (result != 0) {
        pool->freeList = *(void**)((char*)result + 4);
        return result;
    }
    if (pool->used < 0x7f) {
        return (char*)pool->blocks + pool->used++ * 16;
    }
    result = GMemory::Alloc(0x7f4);
    *(void**)((char*)result + 0x7f0) = 0;
    if (pool->blocks != 0) {
        *(void**)((char*)pool->blocks + 0x7f0) = result;
        pool->used = 1;
        pool->blocks = result;
        return result;
    }
    pool->first = result;
    pool->used = 1;
    pool->blocks = result;
    return result;
}
