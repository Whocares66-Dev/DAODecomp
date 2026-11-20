// Candidate for 0x009E9FE0 FUN_009E9FE0. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct ScaleformObject {
    char pad0[7];
    char flag;
    bool FUN_009E9440(unsigned value);
    void FUN_009E9CC0(unsigned value);
    void FUN_009E9FE0(unsigned value);
};

// FUNCTION: 0x009E9FE0
void ScaleformObject::FUN_009E9FE0(unsigned value)
{
    if (flag && FUN_009E9440(value))
        return;
    FUN_009E9CC0(value);
}
