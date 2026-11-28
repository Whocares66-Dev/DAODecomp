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
    void FUN_00920440(GASEnvironment *, GASObject *);
    int pad18[6];
};
namespace GRenderer
{
class Cxform
{
  public:
    Cxform() throw();
    int pad[8];
};
} // namespace GRenderer
class GASColorTransformObject : public GASObject
{
  public:
    virtual ~GASColorTransformObject() throw()
    {
    }
    GRenderer::Cxform cxform;
    __forceinline GASColorTransformObject(GASEnvironment *&env, GASObject *&obj) throw() : GASObject(0)
    {
        ((GASObject *)((char *)this + 0x10))->FUN_00920440(env, obj);
    }
};
struct Value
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
union Arg {
    GASValue *value;
    unsigned char type;
};

template <class T, class U> class GASPrototype : public T
{
  public:
    virtual void vf6();
    virtual bool vf13(GASEnvironment *, char *, GASValue *);
    virtual void vf18();
    virtual void vf19();
    State unk50;
    State unk5c;
    int unk68;
    bool FUN_009C82E0(GASEnvironment *, Arg);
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
// destructor runs after (out of line at 0x009C8F10).
template <class T, class U> GASPrototype<T, U>::~GASPrototype() throw()
{
    ProtoInterfaces *p = (ProtoInterfaces *)unk68;
    if (p)
    {
        p->FUN_00924580(0);
        if (p->table)
            GMemory::Free(p->table);
        GMemory::Free(p);
    }
    FUN_00980BF0(&unk5c);
    FUN_00980BF0(&unk50);
}
typedef void(__thiscall *DispatchFn)(GASObjectInterface *, GASEnvironment *, void *, void *, void *);
// Initializes the color transform prototype and installs its object value.
// FUNCTION: 0x009C8A60
template <>
GASPrototype<GASColorTransformObject, GASEnvironment>::GASPrototype(GASEnvironment *context, GASObject *arg,
                                                                    int *value) throw()
    : GASColorTransformObject(context, arg)
{
    unk50.FUN_00980BA0(0, 2);
    unk50.FUN_00980C30(1);
    unk5c.FUN_00980BA0(0, 2);
    unk5c.FUN_00980C30(1);
    unk68 = 0;
    GASValue temp;
    ((FUN_00982C80 *)&temp)->Run(value);
    Arg a;
    a.value = &temp;
    FUN_009C82E0(context, a);
    if (temp.type >= 5)
        temp.FUN_00983360();
    GASEnvironment *c = context;
    char *object = (char *)unk50.object;
    GASObjectInterface *receiver = (GASObjectInterface *)(object + 0x10);
    void *name = (char *)*(int *)c + 0x11c;
    *(unsigned char *)&arg = 3;
    DispatchFn &method = *(DispatchFn *)(*(char **)(object + 0x10) + 0x30);
    method((GASObjectInterface *volatile &)receiver, c, name, ((Value *)&temp)->FUN_00982B90(this), &arg);
    if (temp.type >= 5)
        temp.FUN_00983360();
}
