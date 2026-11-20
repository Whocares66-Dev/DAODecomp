struct Unknown {
    unsigned short* data;
    unsigned count;
    unsigned short* FUN_00984FC0(unsigned index);
    int FUN_009850D0();
};

// FUNCTION: 0x009850D0
int Unknown::FUN_009850D0() {
    if (count > 0) {
        if (*FUN_00984FC0(count - 1) == 0)
            return 1;
    }
    return 0;
}
