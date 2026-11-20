struct BitFlags {
    int pad[2];
    unsigned flags;
    BitFlags* SetBit(unsigned index, char enabled);
};

// Sets or clears the selected bit in the flags word at +8.
// FUNCTION: 0x00423F80
BitFlags* BitFlags::SetBit(unsigned index, char enabled)
{
    if (index < 0x20) {
        unsigned mask = 1 << index;
        if (enabled)
            flags |= mask;
        else
            flags &= ~mask;
    }
    return this;
}


