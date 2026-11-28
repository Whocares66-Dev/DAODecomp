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
    int pad2[6];
    GASObject(int) throw();
    void vfunction16(void *, void *);
};
struct GASValue;
struct StyleSheetField
{
    int value;
    StyleSheetField(int **c, int a, GASObject *p) : value(0)
    {
        p->GASObject::vfunction16(c, (void *)a);
    }
};
class GASStyleSheetObject : public GASObject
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
    StyleSheetField unk30;
    bool FUN_009AC540(int **, GASValue *);
    GASStyleSheetObject(int **c, int &a) throw() : GASObject(0), unk30(c, a, (GASObject *)((char *)this + 0x10))
    {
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
    void *object;
    int pad[2];
    void FUN_00980BA0(void *, unsigned char);
    void FUN_00980C30(unsigned char);
};
class GASEnvironment;
template <class T, class U> class GASPrototype : public T
{
  public:
    virtual bool vf13(GASEnvironment *, char *, GASValue *);
    virtual void vf18();
    virtual void vf19();
    State unk34;
    State unk40;
    int unk4C;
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
// destructor runs after (inlined in the scalar deleting destructor at 0x009AE480).
template <class T, class U> GASPrototype<T, U>::~GASPrototype() throw()
{
    ProtoInterfaces *p = (ProtoInterfaces *)unk4C;
    if (p)
    {
        p->FUN_00924580(0);
        if (p->table)
            GMemory::Free(p->table);
        GMemory::Free(p);
    }
    FUN_00980BF0(&unk40);
    FUN_00980BF0(&unk34);
}
bool __fastcall FUN_009AC540(char *, void *, int **, GASValue *);
typedef void(__thiscall *DispatchFn)(GASObjectInterface *, int **, void *, void *, void *);
// Initializes the style sheet prototype and installs its object value.
// FUNCTION: 0x009AE260
template <>
GASPrototype<GASStyleSheetObject, GASEnvironment>::GASPrototype(int **context, int arg, int *value) throw()
    : GASStyleSheetObject(context, arg)
{
    unk34.FUN_00980BA0(0, 2);
    unk34.FUN_00980C30(1);
    unk40.FUN_00980BA0(0, 2);
    unk40.FUN_00980C30(1);
    unk4C = 0;
    GASValue temp;
    ((FUN_00982C80 *)&temp)->Run(value);
    FUN_009AC540(context, &temp);
    if (temp.type >= 5)
        temp.FUN_00983360();
    int **c = context;
    char *object = (char *)unk34.object;
    GASObjectInterface *iface = (GASObjectInterface *)(object + 0x10);
    void *name = (char *)*c + 0x11c;
    *(unsigned char *)&arg = 3;
    DispatchFn &method = *(DispatchFn *)(*(char **)(object + 0x10) + 0x30);
    method((GASObjectInterface *volatile &)iface, c, name, ((FUN_00982B90 *)&temp)->Run(this), &arg);
    if (temp.type >= 5)
        temp.FUN_00983360();
}
