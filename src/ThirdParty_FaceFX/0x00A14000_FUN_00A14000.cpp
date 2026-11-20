class FUN_00A14000_Class {
public:
    int pad0[14];
    int unk38;
    int FUN_00A14000(int index);
};

// FUNCTION: 0x00A14000
int FUN_00A14000_Class::FUN_00A14000(int index) {
    return index * 0x20 + unk38;
}
