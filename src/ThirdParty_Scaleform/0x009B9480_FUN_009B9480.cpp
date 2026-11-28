#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
class GASEnvironment;

struct GASValue;
class GASObject : public GRefCountBaseImpl, public GASObjectInterface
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
    GASObject(int) throw();
    void FUN_00920440(GASEnvironment *, GASObject *);
    int pad18[6];
    void FUN_009AC540(GASEnvironment *, GASValue *);
};
class GASBooleanObject : public GASObject
{
  public:
    virtual ~GASBooleanObject() throw();
    unsigned char unk30;
    __forceinline GASBooleanObject(GASEnvironment *&env, GASObject *&obj) throw() : GASObject(0)
    {
        unk30 = 0;
        ((GASObject *)((char *)this + 0x10))->FUN_00920440(env, obj);
    }
};
struct FUN_00982B90
{
    GASValue *Run(GASObject *);
};
struct FUN_00982C80
{
    void *Run(int *);
};
struct State
{
    GASObject *object;
    int pad[2];
    void FUN_00980BA0(void *, unsigned char);
    void FUN_00980C30(unsigned char);
};

template <class T, class U> class GASPrototype : public T
{
  public:
    virtual bool vf13(GASEnvironment *, char *, GASValue *);
    virtual void vf18();
    virtual void vf19();
    State unk34;
    State unk40;
    int unk4c;
    GASPrototype(GASEnvironment *, GASObject *, int *) throw();
    virtual ~GASPrototype() throw();
};
typedef void(__thiscall *DispatchFn)(GASObjectInterface *, GASEnvironment *, void *, void *, void *);
// Initializes the Boolean prototype and installs its object value.
// FUNCTION: 0x009B9480
template <>
GASPrototype<GASBooleanObject, GASEnvironment>::GASPrototype(GASEnvironment *context, GASObject *arg,
                                                             int *value) throw()
    : GASBooleanObject(context, arg)
{
    unk34.FUN_00980BA0(0, 2);
    unk34.FUN_00980C30(1);
    unk40.FUN_00980BA0(0, 2);
    unk40.FUN_00980C30(1);
    unk4c = 0;
    GASValue temp;
    ((FUN_00982C80 *)&temp)->Run(value);
    FUN_009AC540(context, &temp);
    if (temp.type >= 5)
        temp.FUN_00983360();
    GASEnvironment *c = context;
    char *object = (char *)unk34.object;
    GASObjectInterface *receiver = (GASObjectInterface *)(object + 0x10);
    void *name = (char *)*(int *)c + 0x11c;
    *(unsigned char *)&arg = 3;
    DispatchFn &method = *(DispatchFn *)(*(char **)(object + 0x10) + 0x30);
    method((GASObjectInterface *volatile &)receiver, c, name, ((FUN_00982B90 *)&temp)->Run(this), &arg);
    if (temp.type >= 5)
        temp.FUN_00983360();
}
