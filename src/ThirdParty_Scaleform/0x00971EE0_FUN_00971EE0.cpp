#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
class GASEnvironment;

struct GASValue;
class GASObject : public GRefCountBaseImpl, public GASObjectInterface
{
  public:
    GASObject(int) throw();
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
    void vfunction16(GASEnvironment *, GASObject *);
    int pad18[6];
    bool FUN_0096EE10(GASEnvironment *, GASValue *);
};
class GASButtonObject : public GASObject
{
  public:
    virtual ~GASButtonObject() throw();
    int *volatile unk30;
    void *unk34;
    __forceinline GASButtonObject(GASEnvironment *&env, GASObject *&obj) throw() : GASObject(0), unk30(0), unk34(0)
    {
        ((GASObject *)((char *)this + 0x10))->vfunction16(env, obj);
    }
};
struct GASValueObjectInit
{
    GASValue *FUN_00982B90(GASObject *);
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
    State unk38;
    State unk44;
    int unk50;
    GASPrototype(GASEnvironment *, GASObject *, int *) throw();
    virtual ~GASPrototype() throw();
};
struct ProtoInterfaces
{
    void *table;
    void FUN_00924580(int);
};
void __fastcall FUN_00980BF0(State *);
// Frees the interface table and drops both constructor references; the base
// destructor runs after (inlined in the scalar deleting destructor at 0x009721B0).
template <class T, class U> GASPrototype<T, U>::~GASPrototype() throw()
{
    ProtoInterfaces *p = (ProtoInterfaces *)unk50;
    if (p)
    {
        p->FUN_00924580(0);
        if (p->table)
            GMemory::Free(p->table);
        GMemory::Free(p);
    }
    FUN_00980BF0(&unk44);
    FUN_00980BF0(&unk38);
}
typedef void(__thiscall *DispatchFn)(GASObjectInterface *, GASEnvironment *, void *, void *, void *);
// Initializes the button prototype and installs its object value.
// FUNCTION: 0x00971EE0
template <>
GASPrototype<GASButtonObject, GASEnvironment>::GASPrototype(GASEnvironment *context, GASObject *arg, int *value) throw()
    : GASButtonObject(context, arg)
{
    unk38.FUN_00980BA0(0, 2);
    unk38.FUN_00980C30(1);
    unk44.FUN_00980BA0(0, 2);
    unk44.FUN_00980C30(1);
    unk50 = 0;
    GASValue temp;
    ((FUN_00982C80 *)&temp)->Run(value);
    FUN_0096EE10(context, &temp);
    if (temp.type >= 5)
        temp.FUN_00983360();
    GASEnvironment *c = context;
    char *object = (char *)unk38.object;
    GASObjectInterface *receiver = (GASObjectInterface *)(object + 0x10);
    void *name = (char *)*(int *)c + 0x11c;
    *(unsigned char *)&arg = 3;
    DispatchFn &method = *(DispatchFn *)(*(char **)(object + 0x10) + 0x30);
    method((GASObjectInterface *volatile &)receiver, c, name, ((GASValueObjectInit *)&temp)->FUN_00982B90(this), &arg);
    if (temp.type >= 5)
        temp.FUN_00983360();
}
