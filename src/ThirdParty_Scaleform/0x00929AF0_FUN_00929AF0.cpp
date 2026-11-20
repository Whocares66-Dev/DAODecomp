struct FUN_009808A0_Class {
    int unk0, unk4, unk8;
    void FUN_009808A0();
};
struct FUN_00929AF0_Class {
    FUN_009808A0_Class* unk0;
    bool Equal(FUN_009808A0_Class** other, bool comparePointer);
};
// Compares wrapped pointers or their offset-8 fields, initializing the other field if needed.
// FUNCTION: 0x00929AF0
bool FUN_00929AF0_Class::Equal(FUN_009808A0_Class** other, bool comparePointer) {
    if (comparePointer) return unk0 == *other;
    if ((*other)->unk8 == 0) (*other)->FUN_009808A0();
    return unk0->unk8 == (*other)->unk8;
}


