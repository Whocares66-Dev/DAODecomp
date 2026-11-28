class Value
{
  public:
    unsigned char type;
    unsigned char pad1;
    short pad2;
    bool data;
    int other[2];
    void FUN_00983360() throw();
};
class RefThing
{
  public:
    int *FUN_00419080() throw();
};
namespace GMemory
{
void __stdcall Free(void *) throw();
}
class GASObject
{
  public:
    virtual ~GASObject() throw();
    void vfunction13(int *, int *, Value *, bool *) throw();
    bool FUN_00920270(int *, const char *, Value *) throw();
    char pad[0x20];
    int *unk34;
    RefThing *unk38;
};
class GASFunctionObject
{
  public:
    virtual ~GASFunctionObject() throw();
    char pad[0xc];
};
class GASCFunctionObject : public GASFunctionObject, public GASObject
{
  public:
    GASCFunctionObject(int *);
    ~GASCFunctionObject() throw()
    {
    }
};
void FUN_009A4920(int *, GASObject *) throw();
extern int FUN_009BE430;
class GASStageCtorFunction : public GASCFunctionObject
{
  public:
    // Drops the shared reference before the function object goes.
    virtual ~GASStageCtorFunction() throw()
    {
        int *old = unk34;
        if (old && --*old == 0)
            GMemory::Free(old);
    }
    GASStageCtorFunction(int *, RefThing *);
};
// Initializes the stage constructor and its properties.
// FUNCTION: 0x009BD3C0
GASStageCtorFunction::GASStageCtorFunction(int *arg, RefThing *ref) : GASCFunctionObject(&FUN_009BE430)
{
    unk34 = 0;
    unk38 = ref;
    if (ref)
    {
        int *p = ref->FUN_00419080();
        int *old = unk34;
        if (old && --*old == 0)
            GMemory::Free(old);
        unk34 = p;
    }
    else
        unk34 = 0;
    FUN_009A4920(arg, this);
    Value v;
    bool &b = *(bool *)&ref;
    b = false;
    v.type = 10;
    GASObject::vfunction13(arg, (int *)((char *)*arg + 0x1cc), &v, &b);
    if (v.type >= 5)
        v.FUN_00983360();
    b = false;
    v.type = 10;
    GASObject::vfunction13(arg, (int *)((char *)*arg + 0x1d0), &v, &b);
    if (v.type >= 5)
        v.FUN_00983360();
    v.type = 10;
    FUN_00920270(arg, "scaleMode", &v);
    if (v.type >= 5)
        v.FUN_00983360();
    v.type = 10;
    FUN_00920270(arg, "align", &v);
    if (v.type >= 5)
        v.FUN_00983360();
    v.type = 2;
    v.data = 1;
    FUN_00920270(arg, "showMenu", &v);
    if (v.type >= 5)
        v.FUN_00983360();
}
