struct Slot { int unused; void* value; };
struct FUN_009DAC30_Context {
    Slot* items;
    int count;
    int pad08[4];
    int key;
    int FUN_009DABB0(int value);
    int Find(int value);
};

// Forwards an index lookup, then verifies the matched entry's key.
// FUNCTION: 0x009DAC30
int FUN_009DAC30_Context::Find(int value) {
    int index = FUN_009DABB0(value);
    if (index >= count || *(int*)((char*)items[index].value + 0x18) != value)
        index = -1;
    return index;
}
