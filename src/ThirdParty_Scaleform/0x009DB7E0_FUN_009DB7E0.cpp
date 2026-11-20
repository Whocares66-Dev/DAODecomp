struct GFxFile { void FUN_0094C2B0(int a, int b, int c, int d); };
struct FUN_009DB7E0_this {
    int pad[5];
    GFxFile file;
    unsigned char pad2[0x79];
    void FUN_009DB7E0(float a, float b, float c, float d);
};
// FUNCTION: 0x009DB7E0
void FUN_009DB7E0_this::FUN_009DB7E0(float a, float b, float c, float d) {
    int ia = (int)a;
    int ib = (int)b;
    int ic = (int)c;
    int id = (int)d;
    file.FUN_0094C2B0(ia, ib, ic, id);
    *(unsigned char*)((char*)this + 0x8d) = 0;
}
