extern int DAT_00AE5858;
struct FUN_004424B0 {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    FUN_004424B0(int a, int b, int c, int d);
};
// FUNCTION: 0x004424B0
FUN_004424B0::FUN_004424B0(int a, int b, int c, int d) {
    unk08 = c;
    unk0C = d;
    unk00 = (int)&DAT_00AE5858;
    unk10 = a;
    unk14 = b;
}
