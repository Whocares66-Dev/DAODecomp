struct GMatrix2D { void SetIdentity(); };
struct Arg { unsigned char* p; };
struct FUN_009CF450;
void __fastcall FUN_009CEDB0(FUN_009CF450*, Arg);
struct FUN_009CF450 {
    unsigned char unk0;
    unsigned char pad1[7];
    int unk8;
    int unkC;
    GMatrix2D matrix;
    FUN_009CF450* Init(unsigned char*);
};
// Initializes the fields and forwards the supplied pointer.
// FUNCTION: 0x009CF450
FUN_009CF450* FUN_009CF450::Init(unsigned char* param) {
    unk8 = 0;
    unkC = 0;
    matrix.SetIdentity();
    unk0 = 0;
    Arg a = { param };
    FUN_009CEDB0(this, a);
    return this;
}
