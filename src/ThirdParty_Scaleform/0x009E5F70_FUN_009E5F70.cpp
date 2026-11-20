struct FUN_009E5F70_Base {
    unsigned count;
    unsigned capacity;
    int unk8;
    unsigned** data;
    void FUN_009E4C40(unsigned);
};
struct FUN_009E5F70 : FUN_009E5F70_Base {
    void FUN_009E5F70_method(unsigned* value);
};

// Forwards a slot write into an indexed chunk, growing storage when needed.
// FUNCTION: 0x009E5F70
void FUN_009E5F70::FUN_009E5F70_method(unsigned* value) {
    unsigned index = count >> 8;
    if (index >= capacity)
        FUN_009E4C40(index);
    data[index][count & 0xff] = *value;
    ++count;
}
