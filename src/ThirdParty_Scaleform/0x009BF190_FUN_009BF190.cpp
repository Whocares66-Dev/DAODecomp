#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
class GASEnvironment;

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
    int pad[6];
    GASObject(int) throw();
    void vfunction16(int **, int);
};
class GASSelection : public GASObject
{
  public:
    __forceinline GASSelection(int **a, const int &b) throw() : GASObject(0)
    {
        ((GASObject *)((char *)this + 0x10))->vfunction16(a, b);
    }
    virtual ~GASSelection() throw();
};
GASValue *__fastcall FUN_00982B90(GASValue *, void *, GASObject *);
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
    State unk30;
    State unk3C;
    int unk48;
    GASPrototype(int **, int, int *) throw();
    virtual ~GASPrototype() throw();
    void FUN_009CB2C0(int **, GASValue *);
};
struct ProtoInterfaces
{
    void *table;
    void FUN_00924580(int);
};
void __fastcall FUN_00980BF0(State *);
// Frees the interface table and drops both constructor references; the base
// destructor runs after (out of line at 0x009BF280).
template <class T, class U> GASPrototype<T, U>::~GASPrototype() throw()
{
    ProtoInterfaces *p = (ProtoInterfaces *)unk48;
    if (p)
    {
        p->FUN_00924580(0);
        if (p->table)
            GMemory::Free(p->table);
        GMemory::Free(p);
    }
    FUN_00980BF0(&unk3C);
    FUN_00980BF0(&unk30);
}
typedef void(__thiscall *DispatchFn)(GASObjectInterface *, int **, void *, void *, void *);
// Initializes a selection prototype and installs its object value.
// FUNCTION: 0x009BF190
template <>
GASPrototype<GASSelection, GASEnvironment>::GASPrototype(int **context, int arg, int *value) throw()
    : GASSelection(context, arg)
{
    unk30.FUN_00980BA0(0, 2);
    unk30.FUN_00980C30(1);
    unk3C.FUN_00980BA0(0, 2);
    unk3C.FUN_00980C30(1);
    unk48 = 0;
    GASValue temp;
    ((FUN_00982C80 *)&temp)->Run(value);
    FUN_009CB2C0(context, &temp);
    if (temp.type >= 5)
        temp.FUN_00983360();
    int **c = context;
    char *object = (char *)unk30.object;
    GASObjectInterface *iface = (GASObjectInterface *)(object + 0x10);
    void *name = (char *)*c + 0x11c;
    *(unsigned char *)&arg = 3;
    DispatchFn &method = *(DispatchFn *)(*(char **)(object + 0x10) + 0x30);
    method((GASObjectInterface *volatile &)iface, c, name,
           ((GASValue * (__thiscall *)(GASValue *, GASObject *)) FUN_00982B90)(&temp, this), &arg);
    if (temp.type >= 5)
        temp.FUN_00983360();
}
