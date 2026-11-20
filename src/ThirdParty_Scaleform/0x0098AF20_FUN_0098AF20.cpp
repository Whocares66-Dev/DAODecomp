struct Unknown {
    unsigned short* data;
    unsigned count;
    int unk08, unk0C;
    unsigned short* FUN_00984FC0(unsigned index);
    bool FUN_009850D0();
    int FUN_00985120();
    void FUN_009886C0(int value, int flag);
    void FUN_0098A980(int value, int flag);
    void FUN_0098AF20();
};
__declspec(noinline) unsigned short* Unknown::FUN_00984FC0(unsigned index) {
    if (data != 0 && index < count) return data + index;
    return 0;
}
__declspec(noinline) bool Unknown::FUN_009850D0() {
    if (count > 0) {
        if (*FUN_00984FC0(count - 1) == 0) return 1;
    }
    return 0;
}
__declspec(noinline) int Unknown::FUN_00985120() {
    unsigned value = count;
    if (value > 0 && FUN_009850D0()) --value;
    return value;
}
// Removes a trailing element and updates the adjacent collection.
// FUNCTION: 0x0098AF20
void Unknown::FUN_0098AF20() {
    if (FUN_009850D0()) {
        int value = FUN_00985120();
        Unknown* sub = (Unknown*)((char*)this + 0x10);
        sub->FUN_009886C0(value, 1);
        sub->FUN_0098A980(value + 1, 1);
    }
}

