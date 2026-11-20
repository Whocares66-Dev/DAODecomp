struct Inner { void FUN_009DBBB0(int, int, int); };
struct Obj {
    char pad[0x1b4]; Inner* unk1B4;
    void FUN_00966B30(int);
    void FUN_00969230(int, int, int);
};
// FUNCTION: 0x00969230
void Obj::FUN_00969230(int a, int b, int c) {
    FUN_00966B30(1);
    unk1B4->FUN_009DBBB0(a, b, c);
}
