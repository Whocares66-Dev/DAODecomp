struct FeslFlags { int unk0; unsigned int unk4; void Set(unsigned int bit, char value); };
// Sets or clears one bit in the word at offset 4.
// FUNCTION: 0x00423F30
void FeslFlags::Set(unsigned int bit, char value)
{
    if (bit < 0x20) {
        if (value)
            unk4 |= 1 << bit;
        else
            unk4 &= ~(1 << bit);
    }
}
