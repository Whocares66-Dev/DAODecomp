class FUN_009966A0_Class {
public:
    void FUN_00995980();
    int FUN_009966A0();
    char pad0[0x30];
    int value;
    char pad1[0x14e - 0x34];
    unsigned char flags;
};
// FUNCTION: 0x009966A0
int FUN_009966A0_Class::FUN_009966A0() {
    if (flags & 3) {
        FUN_00995980();
        flags &= 0xfc;
    }
    return value;
}
