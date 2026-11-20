struct Block {
    Block* next;
    unsigned size;
};

struct State {
    Block* first;
    Block* current;
    unsigned short remaining;
    unsigned short capacity;

    void* FUN_009448A0(unsigned currentSize, unsigned newBlockSize);
    void* FUN_00946260(unsigned amount, unsigned align, unsigned dataAlignment);
};

// Allocates space for a header and payload, accounting for both alignments.
// FUNCTION: 0x00946260
void* State::FUN_00946260(unsigned amount, unsigned align, unsigned dataAlignment)
{
    unsigned size = align * 3 + amount + 1;
    unsigned alignment = align;
    align *= 3;
    unsigned needed = size;

    if (amount > 0) {
        Block* block = current;
        unsigned extra = 0;
        if (block) {
            unsigned cursor = (unsigned)block + (block->size - remaining) + 9;
            unsigned mask = alignment - 1;
            int residue = mask & cursor;
            extra = (residue + alignment - 1) & ~mask;
            extra -= residue;
            align += cursor;
            cursor = align + extra;
            cursor &= dataAlignment - 1;
            unsigned rounded = (cursor + dataAlignment - 1) & ~(dataAlignment - 1);
            extra += rounded - cursor;
        }
        needed = extra + size;
        if (!block || remaining < needed) {
            extra = ((~(alignment - 1) & alignment) + alignment * 3 - 1 + dataAlignment)
                  & (~(dataAlignment - 1) - size + amount);
        }
        size += extra;
    }
    return FUN_009448A0(needed, size);
}

