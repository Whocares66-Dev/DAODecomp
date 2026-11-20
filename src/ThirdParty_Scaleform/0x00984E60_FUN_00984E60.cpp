struct FUN_00984E60_object {
    int pad0[8];
    unsigned int value;
    unsigned int pad24;
    unsigned short pad28;
    unsigned short flags;
    void Set(unsigned char value);
};

// Updates the top byte of the value and marks a flag.
// FUNCTION: 0x00984E60 FUN_00984E60_object::Set
void FUN_00984E60_object::Set(unsigned char value) {
    flags |= 0x400;
    this->value = (value << 24) | (this->value & 0x00ffffff);
}
