struct FeslValue {
    int unk0;
    signed char unk4, unk5;
    short unk6;
    signed char unk8, unk9, unkA;
    bool FUN_0041DC70(const FeslValue& other) const;
};
// Compares fields in order.
// FUNCTION: 0x0041DC70
bool FeslValue::FUN_0041DC70(const FeslValue& other) const {
    if (unk6 < other.unk6) return true;
    if (unk6 == other.unk6) {
        if (unk4 < other.unk4) return true;
        if (unk4 == other.unk4) {
            if (unk5 < other.unk5) return true;
            if (unk5 == other.unk5) {
                if (unk8 < other.unk8) return true;
                if (unk8 == other.unk8) {
                    if (unk9 < other.unk9) return true;
                    if (unk9 == other.unk9) return unkA < other.unkA;
                }
            }
        }
    }
    return false;
}
