struct FUN_009E3730_type {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int FUN_009E3610(int);
    void FUN_009E33E0(int);
    FUN_009E3730_type* FUN_009E3730(int a, int b);
};

// FUNCTION: 0x009E3730
FUN_009E3730_type* FUN_009E3730_type::FUN_009E3730(int a, int b) {
    unk4 = 0;
    unk0 = 0;
    unk8 = 0;
    unkC = FUN_009E3610(a);
    FUN_009E33E0(b);
    return this;
}
