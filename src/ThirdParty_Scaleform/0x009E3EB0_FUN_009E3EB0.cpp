// Candidate for 0x009E3EB0 FUN_009E3EB0. Check: python tools/daocheck.py <this file>

struct ScaleformHandle;
struct ScaleformHandleLookup {
    int pad0[0x198 / 4];
    unsigned* table[1];
    unsigned lookup(ScaleformHandle* handle);
};

struct ScaleformHandle {
    unsigned unk0;
    unsigned index;
};

// Returns the value associated with a 10-bit handle index, or -1 for the invalid handle.
// FUNCTION: 0x009E3EB0
unsigned ScaleformHandleLookup::lookup(ScaleformHandle* handle) {
    unsigned index = handle->index;
    if (index != 0xffffffff) {
        unsigned** blocks = (unsigned**)table[0];
        unsigned* block = blocks[index >> 10];
        return block[(index & 0x3ff) * 2];
    }
    return 0xffffffff;
}
