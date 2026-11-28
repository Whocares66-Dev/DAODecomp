#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#include "gfx/GMemory.h"
template <class T> class GRefCountBase
{
  public:
    virtual ~GRefCountBase() throw();
    int pad[3];
};

class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface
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
    int pad2[6];
    GASObject(int) throw();
    void vfunction16(void *, void *);
};
class GASDate : public GASObject
{
  public:
    int pad3[12];
    GASDate(int **c, int &a) throw() : GASObject(0)
    {
        ((GASObject *)((char *)this + 0x10))->GASObject::vfunction16(c, (void *)a);
    }
};
GASValue *__fastcall FUN_00982B90(GASValue *, void *, GASObject *);
struct FUN_00982C80
{
    void *Run(int *);
};
struct State
{
    void *object;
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
    virtual bool vf13(GASEnvironment *, char *, GASValue *);
    virtual void vf18();
    virtual void vf19();
    State unk60;
    State unk6C;
    int unk78;
    GASPrototype(int **, int, int *) throw();
    virtual ~GASPrototype() throw();
};
struct ProtoInterfaces
{
    void *table;
    void FUN_00924580(int);
};
void __fastcall FUN_00980BF0(State *);
// Frees the interface table and drops both constructor references; the base
// destructor runs after (out of line at 0x009C34D0).
template <class T, class U> GASPrototype<T, U>::~GASPrototype() throw()
{
    ProtoInterfaces *p = (ProtoInterfaces *)unk78;
    if (p)
    {
        p->FUN_00924580(0);
        if (p->table)
            GMemory::Free(p->table);
        GMemory::Free(p);
    }
    FUN_00980BF0(&unk6C);
    FUN_00980BF0(&unk60);
}
typedef void(__thiscall *DispatchFn)(GASObjectInterface *, int **, void *, void *, void *);
class GASEnvironment;
bool __fastcall FUN_009C2C20(char *, void *, int **, Arg);
// Initializes the date prototype and installs its object value.
// FUNCTION: 0x009C3030
template <>
GASPrototype<GASDate, GASEnvironment>::GASPrototype(int **context, int arg, int *value) throw() : GASDate(context, arg)
{
    unk60.FUN_00980BA0(0, 2);
    unk60.FUN_00980C30(1);
    unk6C.FUN_00980BA0(0, 2);
    unk6C.FUN_00980C30(1);
    unk78 = 0;
    GASValue temp;
    ((FUN_00982C80 *)&temp)->Run(value);
    Arg a;
    a.value = &temp;
    FUN_009C2C20((char *)this, &temp, context, a);
    if (temp.type >= 5)
        temp.FUN_00983360();
    int **c = context;
    char *object = (char *)unk60.object;
    GASObjectInterface *iface = (GASObjectInterface *)((char *)object + 0x10);
    void *name = (char *)*c + 0x11c;
    *(unsigned char *)&arg = 3;
    DispatchFn &method = *(DispatchFn *)(*(char **)((char *)object + 0x10) + 0x30);
    method((GASObjectInterface *volatile &)iface, c, name,
           ((GASValue * (__thiscall *)(GASValue *, GASObject *)) FUN_00982B90)(&temp, this), &arg);
    if (temp.type >= 5)
        temp.FUN_00983360();
}
