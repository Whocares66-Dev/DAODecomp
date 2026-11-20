struct Key { int value; };
struct FUN_0090DA20_Type { bool Compare(const Key& other) const; };
struct FUN_00985930_Type {
    int unk0, unk4, unk8;
    FUN_0090DA20_Type unkC;
    float unk10;
    int unk14, unk18;
    int FUN_00985930(const FUN_00985930_Type& other) const;
};
// Compares the object's fields with another object's fields.
// FUNCTION: 0x00985930
int FUN_00985930_Type::FUN_00985930(const FUN_00985930_Type& other) const {
    if (unk4 == other.unk4 && unk14 == other.unk14 && unk8 == other.unk8 &&
        unkC.Compare(*(const Key*)&other.unkC) && unk10 == other.unk10 && unk18 == other.unk18)
        return 1;
    return 0;
}
