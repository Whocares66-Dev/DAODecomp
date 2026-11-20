struct FUN_009DD290 {
    int unk0, unk4, unk8, unkC, unk10;
    FUN_009DD290& operator=(const FUN_009DD290& other);
};

// FUNCTION: 0x009DD290
FUN_009DD290& FUN_009DD290::operator=(const FUN_009DD290& other) {
    unk0 = other.unk0;
    unk4 = other.unk4;
    unk8 = other.unk8;
    unkC = other.unkC;
    unk10 = other.unk10;
    return *this;
}
