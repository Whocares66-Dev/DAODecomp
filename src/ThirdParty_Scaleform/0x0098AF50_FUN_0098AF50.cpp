// Candidate for 0x0098AF50 FUN_0098AF50.

struct Sub10 {
    void FUN_0098A980(int a, int b);
};

struct Obj {
    unsigned short* data;
    unsigned count;
    unsigned short* FUN_00984FC0(unsigned index);
    bool FUN_009850D0();
    int FUN_00985120();
    void Trim();
    int pad0[2];
    Sub10 sub10;
    void Func();
};

// Stand-in body for the callee 0x009850D0: reads only, so the compiler knows it keeps ecx.
bool Obj::FUN_009850D0() {
    return count > 0;
}

// FUNCTION: 0x0098AF50
void Obj::Func() {
    if (FUN_009850D0()) {
        sub10.FUN_0098A980(FUN_00985120(), 1);
        Trim();
    }
}
