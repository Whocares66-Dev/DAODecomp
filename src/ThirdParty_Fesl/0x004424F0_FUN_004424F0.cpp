struct FeslValue {
    int unk0, unk4;
    __int64 unk8;
    __int64 unk10;
    bool FUN_004424F0(const FeslValue& other);
};
// Compares the two pairs of signed 64-bit values.
// FUNCTION: 0x004424F0
bool FeslValue::FUN_004424F0(const FeslValue& other) {
    if (unk10 < other.unk10) return 1;
    return unk10 == other.unk10 && unk8 < other.unk8;

}


