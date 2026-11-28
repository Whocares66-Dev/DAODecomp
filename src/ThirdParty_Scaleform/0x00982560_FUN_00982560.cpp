#include "gfx/GMemory.h"
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
typedef unsigned int size_t_;
inline void *operator new(size_t_, void *p, int) throw()
{
    return p;
}
class GASCFunctionObject;
typedef void(__fastcall *HookFn)(GASCFunctionObject *, int);
template <class T> class GRefCountBase
{
  public:
    virtual ~GRefCountBase();
    int f4;
    HookFn *f8;
    int padc;
};
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface
{
  public:
    GASObject(int);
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
class GASFunctionObject : public GASObject
{
  public:
    GASFunctionObject(int);
    virtual ~GASFunctionObject();
};
class GASCFunctionObject : public GASFunctionObject
{
  public:
    int pad[6];
    GASCFunctionObject(int);
    virtual ~GASCFunctionObject();
    int unk30;
};
struct Owner
{
    void FUN_00984200(GASCFunctionObject *);
};
struct Ctx
{
    int a;
    Owner *owner;
    int pad[4];
    int arg;
};

// Creates a GASCFunctionObject, hands it to the owner at +4, then calls its
// hook.
// FUNCTION: 0x00982560
void FUN_00982560(Ctx *ctx)
{
    GASCFunctionObject *m = (GASCFunctionObject *)GMemory::Alloc(0x34);
    GASCFunctionObject *p;
    if (m)
    {
        m->f4 = 0x56471e89;
        m->f8 = (HookFn *)0x9fe1234a;
        p = new (m, 0) GASCFunctionObject(ctx->arg);
    }
    else
    {
        p = 0;
    }
    ctx->owner->FUN_00984200(p);
    if (p)
        p->f8[1](p, 0);
}
