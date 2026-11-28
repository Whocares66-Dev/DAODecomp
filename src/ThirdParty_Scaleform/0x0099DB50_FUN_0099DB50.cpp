#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
struct GASObject;
struct FUN_00982B90
{
    GASValue *Run(GASObject *) throw();
};
struct FUN_00982C80
{
    void *Run(int *) throw();
};
typedef void(__thiscall *Invoke)(GASObjectInterface *, int **, void *, GASValue *, void *);
struct Dispatch
{
    void *pad[12];
    Invoke invoke;
};
struct State
{
    GASObject *object;
    int unk4;
    int unk8;
    void FUN_00980BA0(void *, unsigned char) throw();
    void FUN_00980C30(unsigned char) throw();
};
union Arg {
    GASValue *value;
    unsigned char type;
};

struct GASObject : GRefCountBaseImpl, GASObjectInterface
{
    int pad18[6];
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
    GASObject(int **) throw();
    void FUN_009CB2C0(int **, Arg) throw();
};
template <class T, class U> struct GASPrototype : T
{
    State unk30;
    State unk3C;
    int unk48;
    GASPrototype(int **, int *) throw();
};
struct GASEnvironment;
// Initializes the prototype and binds its object value.
// FUNCTION: 0x0099DB50
template <> GASPrototype<GASObject, GASEnvironment>::GASPrototype(int **context, int *p) throw() : GASObject(context)
{
    unk30.FUN_00980BA0(0, 2);
    unk30.FUN_00980C30(1);
    unk3C.FUN_00980BA0(0, 2);
    unk3C.FUN_00980C30(1);
    unk48 = 0;
    GASValue v;
    ((FUN_00982C80 *)&v)->Run(p);
    Arg arg;
    arg.value = &v;
    FUN_009CB2C0(context, arg);
    if (v.type >= 5)
        v.FUN_00983360();
    GASObject *object = unk30.object;
    __assume(object != 0);
    GASObjectInterface *iface = static_cast<GASObjectInterface *>(object);
    char *c = (char *)*context + 0x11c;
    unsigned char flags = 3;
    p = (int *)iface;
    Invoke *invoke = &(*(Dispatch **)iface)->invoke;
    (*invoke)((GASObjectInterface *)p, context, c, ((FUN_00982B90 *)&v)->Run(this), &flags);
    if (v.type >= 5)
        v.FUN_00983360();
}
