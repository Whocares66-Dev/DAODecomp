#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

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
    void vfunction16(GASEnvironment *, GASObject *);
    int pad18[6];
};
int **__fastcall FUN_0090F280(int **);
class GASNumberObject : public GASObject
{
  public:
    double unk30;
    int unk38[2];
    static void *vftable;
    static void *vftable_at_10;
    virtual ~GASNumberObject() throw();
    bool FUN_009BC470(GASEnvironment *, GASValue *);
    __forceinline GASNumberObject(GASEnvironment *&env, GASObject *&obj) throw() : GASObject(0)
    {
        unk30 = 0.0;
        *(void **)this = &vftable;
        *(void **)((char *)this + 0x10) = &vftable_at_10;
        FUN_0090F280((int **)unk38);
        ((GASObject *)((char *)this + 0x10))->vfunction16(env, obj);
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
    State unk40;
    State unk4c;
    int unk58;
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
// destructor runs after (inlined in the scalar deleting destructor at 0x009B3790).
template <class T, class U> GASPrototype<T, U>::~GASPrototype() throw()
{
    ProtoInterfaces *p = (ProtoInterfaces *)unk58;
    if (p)
    {
        p->FUN_00924580(0);
        if (p->table)
            GMemory::Free(p->table);
        GMemory::Free(p);
    }
    FUN_00980BF0(&unk4c);
    FUN_00980BF0(&unk40);
}
typedef void(__thiscall *DispatchFn)(GASObjectInterface *, GASEnvironment *, void *, void *, void *);
// Initializes a number prototype and installs its object value.
// FUNCTION: 0x009B32E0
template <>
GASPrototype<GASNumberObject, GASEnvironment>::GASPrototype(GASEnvironment *context, GASObject *arg, int *value) throw()
    : GASNumberObject(context, arg)
{
    unk40.FUN_00980BA0(0, 2);
    unk40.FUN_00980C30(1);
    unk4c.FUN_00980BA0(0, 2);
    unk4c.FUN_00980C30(1);
    unk58 = 0;
    GASValue temp;
    ((FUN_00982C80 *)&temp)->Run(value);
    FUN_009BC470(context, &temp);
    if (temp.type >= 5)
        temp.FUN_00983360();
    GASEnvironment *c = context;
    char *object = (char *)unk40.object;
    GASObjectInterface *receiver = (GASObjectInterface *)(object + 0x10);
    void *name = (char *)*(int *)c + 0x11c;
    *(unsigned char *)&arg = 3;
    DispatchFn &method = *(DispatchFn *)(*(char **)(object + 0x10) + 0x30);
    method((GASObjectInterface *volatile &)receiver, c, name, ((FUN_00982B90 *)&temp)->Run(this), &arg);
    if (temp.type >= 5)
        temp.FUN_00983360();
}
