struct Wrapper {
    int pad0[8];
    int unk20;
    int unk24;
    void FUN_0098C950(int, int, int, int, int);
    void FUN_0098D570(int a, int b, int c);
};
// Forwards three arguments and two fields to another function.
// FUNCTION: 0x0098D570
void Wrapper::FUN_0098D570(int a, int b, int c) {
    FUN_0098C950(a, b, c, unk24, unk20);
}
