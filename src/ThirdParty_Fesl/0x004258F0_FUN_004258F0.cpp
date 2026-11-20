struct FUN_004258F0 {
    unsigned* first;
    int unk4;
    unsigned* buffer;
    unsigned* end;
    unsigned capacity;
    FUN_004258F0(int param_1);
};

// Initializes an array-like buffer and links its 0x1c-byte records.
// FUNCTION: 0x004258F0
FUN_004258F0::FUN_004258F0(int param_1) {
    unsigned* p = (unsigned*)((param_1 + 3) & 0xfffffffc);
    first = p;
    while (p < (unsigned*)(param_1 + 0x364)) {
        *p = (unsigned)(p + 7);
        p += 7;
    }
    *p = 0;
    buffer = (unsigned*)param_1;
    end = (unsigned*)(param_1 + 0x380);
    capacity = 0x1c;
}
