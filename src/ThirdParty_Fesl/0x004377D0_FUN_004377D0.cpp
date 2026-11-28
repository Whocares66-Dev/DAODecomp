struct FUN_00424420_Type
{
    int data[16];
    FUN_00424420_Type();
};
struct FUN_004244C0_Class
{
    void Init();
};
struct State
{
    virtual void f0();
    virtual void f1();
    virtual int f2();
};
struct Sink
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(void *);
};
struct Service
{
    virtual Sink *f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13(void *, int, int, int);
};
struct Manager
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual Service *f24();
};
State *FUN_0041E260();
extern Manager *DAT_00C1D9E4;
// Sends a constructed request through the Fesl service when its state permits.
// FUNCTION: 0x004377D0
void __stdcall FUN_004377D0(int a, int b, int c)
{
    int buffer[16];
    if (FUN_0041E260() && (FUN_0041E260()->f2() == 5 || FUN_0041E260()->f2() == 4))
    {
        ((FUN_00424420_Type *)buffer)->FUN_00424420_Type::FUN_00424420_Type();
        DAT_00C1D9E4->f24()->f13(buffer, a, b, c);
        DAT_00C1D9E4->f24()->f0()->f3(buffer);
        ((FUN_004244C0_Class *)buffer)->Init();
    }
}
