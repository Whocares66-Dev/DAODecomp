class GFxStub {
public:
    void FUN_0098C2B0();
    void Forward(int a1, int a2, int a3);
    void FUN_0098D590(int a, int b);
};

// Forwards two arguments and the constant 1 after invoking the stub's setup method.
// FUNCTION: 0x0098D590
void GFxStub::FUN_0098D590(int a, int b)
{
    FUN_0098C2B0();
    Forward(a, b, 1);
}
