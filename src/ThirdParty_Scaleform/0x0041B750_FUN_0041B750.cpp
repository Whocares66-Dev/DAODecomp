struct AllocIface {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int* v5(int a, int b, int c);
};
AllocIface* FUN_004191c0();
int* FUN_0041B560(int* param1, int param2, int param3, int param4, int param5, int param6);
extern AllocIface* DAT_00c1d99c;

// Looks up (lazily creating) the global object, calls its slot 5, and forwards the result to FUN_0041B560.
// FUNCTION: 0x0041B750
int* __stdcall FUN_0041B750(int a0, int a1, int a2, int a3, int a4, int a5, int a6)
{
    if (DAT_00c1d99c == 0)
        DAT_00c1d99c = FUN_004191c0();
    int* r = DAT_00c1d99c->v5(a0 + 4, a1, a2 + 8);
    if (r == 0)
        return r;
    return FUN_0041B560(r, a0, a3, a4, a5, a6);
}
