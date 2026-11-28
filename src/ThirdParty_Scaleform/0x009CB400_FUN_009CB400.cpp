class GASObject
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual bool vfunction7(int a, int *b, unsigned char *out);
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual int vf34(char *p, int value);
};

struct GASStringContext
{
    bool FUN_0092A6D0(int value, const char *name);
};
struct ContextOwner
{
    int pad[0x78 / 4];
    GASStringContext context;
};
struct Output
{
    int FUN_00983360();
};
struct AvailableObject
{
    int pad[0xd4 / 4];
    int value;
};

struct GASExternalInterfaceCtorFunction : GASObject
{
    bool vfunction7(int a, int *b, unsigned char *out);
};

AvailableObject *__fastcall FUN_00930D10(char *object);

// Checks for the special "available" property and writes its result.
// FUNCTION: 0x009CB400
bool GASExternalInterfaceCtorFunction::vfunction7(int a, int *b, unsigned char *out)
{
    if (((ContextOwner *)a)->context.FUN_0092A6D0((int)b, "available"))
    {
        AvailableObject *object = FUN_00930D10((char *)a);
        int flag = object->value;
        ((Output *)out)->FUN_00983360();
        out[4] = flag != 0;
        out[0] = 2;
        return 1;
    }
    return GASObject::vfunction7(a, b, out);
}
