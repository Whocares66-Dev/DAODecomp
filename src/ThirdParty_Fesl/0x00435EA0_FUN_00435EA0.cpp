// The vtable at 0x00AE51B0 contains this wrapper; its class name is unknown.
static struct {
    void FUN_00435360(int a, int b, int c, int d, int e);
    // Forwards four arguments to the same object with a zero final flag.
    // FUNCTION: 0x00435EA0
    __declspec(noinline) void FUN_00435EA0(int a, int b, int c, int d)
    {
        FUN_00435360(a, b, c, d, 0);
    }
} feslObject;
void EmitWrapper(int a, int b, int c, int d) { feslObject.FUN_00435EA0(a, b, c, d); }
