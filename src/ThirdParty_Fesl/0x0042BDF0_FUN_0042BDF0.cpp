struct Obj {
    int pad[6]; int unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char*, int);
    void FUN_0042BAC0(Obj*, int, int, int, int);
    void FUN_0042BDF0(Obj*, int, int, int, int);
};
extern int DAT_00BF1658;
// FUNCTION: 0x0042BDF0
void Obj::FUN_0042BDF0(Obj* a, int b, int c, int d, int e) {
    int x = DAT_00BF1658;
    a->FUN_0041FE20();
    a->unk18 = 0x61636869;
    a->FUN_00424690("TXN", x);
    FUN_0042BAC0(a, b, c, d, e);
}
