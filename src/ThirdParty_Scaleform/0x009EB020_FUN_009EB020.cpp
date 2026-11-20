struct Obj {
    char pad0[0x8c];
    char unk8c;
    void FUN_009F3A00(float, int);
    void FUN_009F3430();
    void FUN_009EB020(float a, int b);
};

// FUNCTION: 0x009EB020
void Obj::FUN_009EB020(float a, int b) {
    FUN_009F3A00(a, b);
    if (unk8c)
        FUN_009F3430();
}
