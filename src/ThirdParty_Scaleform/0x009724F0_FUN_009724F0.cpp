struct Value009724F0 {
    int unk0;
    short unk4;
    char unk6, unk7, unk8, unk9, unkA, unkB;
    int FUN_009724F0(const Value009724F0& other);
};
// Compares the twelve-byte value field by field.
// FUNCTION: 0x009724F0
int Value009724F0::FUN_009724F0(const Value009724F0& other) {
    if (unk0 == other.unk0 && unk4 == other.unk4 && unk6 == other.unk6 && unk7 == other.unk7 && unk8 == other.unk8 && unk9 == other.unk9 && unkA == other.unkA && unkB == other.unkB)
        return 1;
    return 0;
}
