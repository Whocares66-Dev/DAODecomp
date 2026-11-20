struct StrNode {
    int a, b, c; int refCount;
    void FUN_009802B0();
    void Release() { if (--refCount == 0) FUN_009802B0(); }
};
struct Ctx {
    int FUN_00983980(StrNode** s, int a, int b);
};
struct Obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bool v4(int a, int r, int c, StrNode* d);
    bool Run(int a1, Ctx* a2, int a3, StrNode* a4);
};

// FUNCTION: 0x0099AE10
bool Obj::Run(int a1, Ctx* a2, int a3, StrNode* a4)
{
    bool r = v4(a1, a2->FUN_00983980(&a4, a1, -1), a3, a4);
    a4->Release();
    return r;
}
