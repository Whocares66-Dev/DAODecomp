// Candidate for 0x0097FE10 FUN_0097FE10. Check: python tools/daocheck.py <this file>
// Small-block pool allocator: sizes below 12 come from a free list at +0xc, larger ones go to GMemory::Alloc.

struct GMemory {
    static void* __stdcall Alloc(unsigned int size);
};

struct FreeListNode {
    FreeListNode* next;
};

struct ScaleformFreeList {
    int unk0;
    int unk4;
    int unk8;
    FreeListNode* freeHead;   // +0xc
    void FUN_0097FDB0();
    void* FUN_0097FE10(unsigned int size);
};

// FUNCTION: 0x0097FE10
void* ScaleformFreeList::FUN_0097FE10(unsigned int size)
{
    if (size < 0xc) {
        if (freeHead == 0) {
            FUN_0097FDB0();
        }
        void* result = 0;
        FreeListNode* p = freeHead;
        if (p != 0) {
            result = p;
            freeHead = p->next;
        }
        return result;
    }
    size = size + 1;
    return GMemory::Alloc(size);
}
