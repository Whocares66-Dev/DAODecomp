struct FUN_00982C80
{
    unsigned int type;
    int a, b, c;
    void *Run(int *param);
};
struct FUN_00983360
{
    void Run();
};
struct FUN_00980D20
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12(int **, void *, void *, unsigned char *);
    void Run(int **param1, int *param2);
};
// Initializes a value and passes it along with the input object to a virtual
// method.
// FUNCTION: 0x00980D20
void FUN_00980D20::Run(int **param1, int *param2)
{
    unsigned char type = 3;
    FUN_00982C80 value;
    void *field = (char *)*param1 + 0x124;
    v12(param1, field, value.Run(param2), &type);
    if ((unsigned char)value.type >= 5)
        ((FUN_00983360 *)&value)->Run();
}
