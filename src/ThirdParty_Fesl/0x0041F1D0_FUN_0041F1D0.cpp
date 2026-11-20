// Candidate for 0x0041F1D0 FUN_0041F1D0. Check: python tools/daocheck.py <this file>
// Stores three stack arguments into this+0x2c, +0x30, +0x34 (no class name known).

class FeslObject {
public:
    char pad0[0x2c];
    int unk2C;
    int unk30;
    int unk34;
    void FUN_0041F1D0(int a, int b, int c);
};

// FUNCTION: 0x0041F1D0
void FeslObject::FUN_0041F1D0(int a, int b, int c)
{
    unk2C = b;
    unk30 = c;
    unk34 = a;
}
