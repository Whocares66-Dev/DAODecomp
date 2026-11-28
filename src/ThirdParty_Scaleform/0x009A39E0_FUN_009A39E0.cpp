#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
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
    void FUN_009A1480(int **, void *);
};
class GASTextFormatObject : public GASObject
{
  public:
    int pad30[22];
    GASTextFormatObject(int **, int) throw();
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
    State unk88;
    State unk94;
    int unkA0;
    GASPrototype(int **, int, int *) throw();
    virtual ~GASPrototype() throw();
};
typedef void(__thiscall *DispatchFn)(GASObjectInterface *, int **, void *, void *, void *);
class GASEnvironment;
// Initializes the text format prototype and installs its object value.
// FUNCTION: 0x009A39E0
template <>
GASPrototype<GASTextFormatObject, GASEnvironment>::GASPrototype(int **context, int arg, int *value) throw()
    : GASTextFormatObject(context, arg)
{
    unk88.FUN_00980BA0(0, 2);
    unk88.FUN_00980C30(1);
    unk94.FUN_00980BA0(0, 2);
    unk94.FUN_00980C30(1);
    unkA0 = 0;
    GASValue temp;
    ((FUN_00982C80 *)&temp)->Run(value);
    FUN_009A1480(context, &temp);
    if (temp.type >= 5)
        temp.FUN_00983360();
    int **c = context;
    char *object = (char *)unk88.object;
    context = (int **)((char *)object + 0x10);
    void *name = (char *)*c + 0x11c;
    *(unsigned char *)&arg = 3;
    DispatchFn &method = *(DispatchFn *)(*(char **)((char *)object + 0x10) + 0x30);
    method((GASObjectInterface *volatile &)context, c, name, ((FUN_00982B90 *)&temp)->Run(this), &arg);
    if (temp.type >= 5)
        temp.FUN_00983360();
}
