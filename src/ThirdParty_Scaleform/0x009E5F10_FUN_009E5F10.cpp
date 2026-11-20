struct FUN_009E5F10 {
    unsigned count;
    unsigned capacity;
    int unk08;
    unsigned* blocks;
    void Add(const unsigned* value);
};
void __stdcall FUN_009E4B60(unsigned index);
// FUNCTION: 0x009E5F10
void FUN_009E5F10::Add(const unsigned* value) {
    unsigned block = count >> 6;
    if (block >= capacity) FUN_009E4B60(block);
    unsigned* dst = (unsigned*)((char*)blocks[block] + (count & 0x3f) * 24);
    dst[0] = value[0]; dst[1] = value[1]; dst[2] = value[2];
    dst[3] = value[3]; dst[4] = value[4]; dst[5] = value[5];
    ++count;
}
