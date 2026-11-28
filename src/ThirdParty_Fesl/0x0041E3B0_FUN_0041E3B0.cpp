struct Callback
{
    virtual void f0();
    virtual void f1();
    virtual void f2(int, int *);
};
struct Operation
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4(void *, int);
};
struct Context
{
    char pad[0x33c0];
    Callback *callback;
};
typedef struct
{
    char pad[0xf0];
    Operation *operation;
    Context *context;
    int unkF8;
    void *unkFC;
    short unk100;
    void FUN_0041E3B0(int, void *);
} FeslObject;
// Starts an operation or reports an error when its argument is null.
// FUNCTION: 0x0041E3B0
void FeslObject::FUN_0041E3B0(int value, void *arg)
{
    if (arg)
    {
        context->callback->f2(2, 0);
        unk100 = value;
        unkFC = arg;
        operation->f4(&unkF8, 0);
    }
    else
    {
        int error = -0xcb;
        context->callback->f2(0, &error);
    }
}
