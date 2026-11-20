struct Args { int a, b; volatile int c; int d, e, f; };
// The object's class name is unknown; its vtable is present in the instructions.
struct {
    virtual void slot0();
    virtual void slot4();
    virtual void slot8();
    virtual void slotC();
    virtual void slot10();
    virtual void slot14();
    virtual void slot18(int, Args*, int);
    // Initializes a six-word argument block and forwards it through virtual slot 0x18.
    // FUNCTION: 0x00424F80
    __declspec(noinline) void FUN_00424F80(int a, int b, int c) {
        Args args;
        args.c = 0;
        args.a = 0; args.b = 0; args.d = 0; args.e = 0; args.f = 0;
        args.c = b;
        slot18(a, &args, c);
    }
} *object;
void emit(int a, int b, int c) { object->FUN_00424F80(a,b,c); }
