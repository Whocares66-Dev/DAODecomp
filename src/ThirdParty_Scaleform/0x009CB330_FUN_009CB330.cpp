#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
GASValue *__fastcall FUN_00982C30(GASValue *, void *, int *);
class GASObject
{
  public:
    virtual ~GASObject() throw();
    int pad[3];
};
class GASFunctionObject : public GASObject, public GASObjectInterface
{
  public:
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual bool vf13(GASEnvironment *, char *, GASValue *);
    virtual void vf15();
    int pad[6];
};
class GASCFunctionObject : public GASFunctionObject
{
  public:
    GASCFunctionObject(int *) throw();
    int *p;
};
class Ctx;
class GASExternalInterfaceCtorFunction : public GASCFunctionObject
{
  public:
    GASExternalInterfaceCtorFunction(Ctx *) throw();
};
class Obj
{
  public:
    bool FUN_00920270(Ctx *, const char *, GASValue *);
    bool FUN_009202F0(Ctx *, const char *, GASValue *, void *);
};
extern int FUN_009BE240;
struct Entry
{
    const char *name;
    int *function;
};
extern Entry DAT_00B54C50[];
// Initializes the external interface functions.
// FUNCTION: 0x009CB330
GASExternalInterfaceCtorFunction::GASExternalInterfaceCtorFunction(Ctx *ctx) throw() : GASCFunctionObject(&FUN_009BE240)
{
    Obj *object = (Obj *)(GASObjectInterface *)this;
    Ctx *saved = *(Ctx *volatile *)&ctx;
    GASValue value;
    value.type = 10;
    object->FUN_00920270(saved, "available", &value);
    if (value.type >= 5)
        value.FUN_00983360();
    for (int i = 0; DAT_00B54C50[i].name; ++i)
    {

        object->FUN_009202F0(
            saved, DAT_00B54C50[i].name,
            ((GASValue * (__thiscall *)(GASValue *, int *)) FUN_00982C30)(&value, DAT_00B54C50[i].function),
            (*(unsigned char *)&ctx = 7, &ctx));
        if (value.type >= 5)
            value.FUN_00983360();
    }
}
