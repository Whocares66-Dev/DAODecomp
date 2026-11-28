#include "gfx/GMemory.h"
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
    int pad2[6];
    GASObject(int) throw();
    void vfunction16(void *, void *);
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
};
struct Ref;
struct RefTarget
{
    void *unk0;
    void(__fastcall *unk4)(Ref *, int);
};
struct Ref
{
    int unk0, unk4;
    RefTarget *unk8;
};
struct Source
{
    Ref **FUN_00939640(Ref **, int);
};
class RefThing
{
  public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual char *f23();
    int *FUN_00419080();
};
class GASTextFieldObject : public GASObject
{
  public:
    int *unk30;
    RefThing *unk34;
    int unk38;
    GASTextFieldObject(Source *, RefThing *) throw();
};
// Initializes a text field object using its associated state.
// FUNCTION: 0x00929900
GASTextFieldObject::GASTextFieldObject(Source *source, RefThing *volatile input) throw() : GASObject(0)
{
    RefThing *obj = input;
    unk30 = 0;
    unk34 = obj;
    if (obj)
    {
        int *p = obj->FUN_00419080();
        int *old = unk30;
        if (old && --*old == 0)
            GMemory::Free(old);
        unk30 = p;
    }
    else
        unk30 = 0;
    char *p = obj->f23();
    Ref **ref = source->FUN_00939640((Ref **)&input, 10);
    ((GASObject *)((char *)this + 16))->GASObject::vfunction16(p + 0x78, *ref);
    Ref *r = (Ref *)input;
    if (r)
    {
        r->unk8->unk4(r, 0);
    }
    unk38 = 0;
}
