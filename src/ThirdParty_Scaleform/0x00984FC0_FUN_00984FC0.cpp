struct Unknown {
    unsigned short* data;
    unsigned count;
    unsigned short* FUN_00984FC0(unsigned index);
};
// FUNCTION: 0x00984FC0
unsigned short* Unknown::FUN_00984FC0(unsigned index) {
    if (data != 0 && index < count)
        return data + index;
    return 0;
}
