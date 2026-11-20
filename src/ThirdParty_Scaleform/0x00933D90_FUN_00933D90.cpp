// Finds an element in a segmented sequence by its reverse index.
struct FUN_00933D90_Context {
    int pad00[2];
    char* unk08;
    char* unk0C;
    int pad10[2];
    char** unk18;
    unsigned int unk1C;
    char* FUN_00933D90(unsigned int index);
};

// FUNCTION: 0x00933D90
char* FUN_00933D90_Context::FUN_00933D90(unsigned int index) {
    char* result = 0;
    unsigned int limit = ((unk08 - unk0C) >> 4) + (unk1C - 1) * 32;
    if (index <= limit) {
        unsigned int offset = limit - index;
        result = unk18[offset >> 5] + (offset & 31) * 16;
    }
    return result;
}
