class FUN_00417030_Type {
public:
    int pad[6];
    int unk18;
    int unk1C;
    int GetDifference();
};
// FUNCTION: 0x00417030
int FUN_00417030_Type::GetDifference() {
    int lower = *(volatile int*)&unk1C;
    return unk18 - lower;
}
