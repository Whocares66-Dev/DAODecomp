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
    void FUN_009200A0(int **, void *);
};
class GASTextFieldObject : public GASObject
{
  public:
    int unk30, unk34, unk38;
    GASTextFieldObject(int **, int) throw();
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
    void *object;
    int pad[2];
    void FUN_00980BA0(void *, unsigned char);
    void FUN_00980C30(unsigned char);
};
template <class T, class U> class GASPrototype : public T
{
  public:
    State unk3c;
    State unk48;
    int unk54;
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
// destructor runs after (inlined in the scalar deleting destructor at 0x0092F8C0).
template <class T, class U> GASPrototype<T, U>::~GASPrototype() throw()
{
    ProtoInterfaces *p = (ProtoInterfaces *)unk54;
    if (p)
    {
        p->FUN_00924580(0);
        if (p->table)
            GMemory::Free(p->table);
        GMemory::Free(p);
    }
    FUN_00980BF0(&unk48);
    FUN_00980BF0(&unk3c);
}
typedef void(__thiscall *DispatchFn)(GASObjectInterface *, int **, void *, void *, void *);
class GASEnvironment;
// Initializes the text field prototype and installs its object value.
// FUNCTION: 0x00929A10
template <>
GASPrototype<GASTextFieldObject, GASEnvironment>::GASPrototype(int **context, int arg, int *value) throw()
    : GASTextFieldObject(context, arg)
{
    unk3c.FUN_00980BA0(0, 2);
    unk3c.FUN_00980C30(1);
    unk48.FUN_00980BA0(0, 2);
    unk48.FUN_00980C30(1);
    unk54 = 0;
    GASValue temp;
    ((FUN_00982C80 *)&temp)->Run(value);
    FUN_009200A0(context, &temp);
    if (temp.type >= 5)
        temp.FUN_00983360();
    int **c = context;
    char *object = (char *)unk3c.object;
    context = (int **)((char *)object + 0x10);
    void *name = (char *)*c + 0x11c;
    *(unsigned char *)&arg = 3;
    DispatchFn &method = *(DispatchFn *)(*(char **)((char *)object + 0x10) + 0x30);
    method((GASObjectInterface *volatile &)context, c, name, ((FUN_00982B90 *)&temp)->Run(this), &arg);
    if (temp.type >= 5)
        temp.FUN_00983360();
}
