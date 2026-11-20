struct GMemory {
    static void* __stdcall Alloc(unsigned size);
};

// Stand-in for the unnamed owner; prepends an allocation header to its chain.
struct FUN_00917220 {
    int unk0;
    int unk4;
    unsigned* head;
    unsigned* Add(unsigned size);
};

// FUNCTION: 0x00917220
unsigned* FUN_00917220::Add(unsigned size)
{
    unsigned* node = (unsigned*)GMemory::Alloc(size + 4);
    if (!node)
        return 0;
    *node = (unsigned)head;
    head = node;
    return node + 1;
}
