struct FUN_00423FB0_Object {
    int pad0[2];
    unsigned flags;
    bool TestBit(int bit) const;
};

// Tests the bit selected by bit in the flags word at +8.
// FUNCTION: 0x00423FB0
bool FUN_00423FB0_Object::TestBit(int bit) const {
    return (1 << (bit & 0x1f) & flags) != 0;
}
