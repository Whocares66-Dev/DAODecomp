struct GFxFile {
    int pad0[5];
    int unk14;
    int unk18;
    void FUN_0094C030(int, int, int, int, int);
    void FUN_0094C2B0(int, int, int, int);
};
// FUNCTION: 0x0094C2B0
void GFxFile::FUN_0094C2B0(int a, int b, int c, int d) {
    FUN_0094C030(a - unk14, b - unk18, c - a, d - b, 0);
}
