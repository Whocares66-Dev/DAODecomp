struct Subobject {
    void FUN_004172D0(int);
};
struct FUN_0096B000 {
    int pad[6];
    volatile int unk18;
    int unk1C;
    Subobject sub;
    void Run();
};
// FUNCTION: 0x0096B000
void FUN_0096B000::Run()
{
    unk18 = 1;
    sub.FUN_004172D0(1);
}
