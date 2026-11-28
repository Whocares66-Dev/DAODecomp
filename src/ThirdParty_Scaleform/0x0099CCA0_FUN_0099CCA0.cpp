#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
struct GASObject;

struct GASObject;
struct GASRefVTable
{
    void(__thiscall *AddRef)(GASObject *);
    void(__fastcall *Release)(GASObject *, int) throw();
};

void __fastcall FUN_00939640(void *, void *, GASObject **, int);
void __fastcall FUN_00980BA0(char *, void *, void *, unsigned char);
class GASObject : public GRefCountBaseImpl, public GASObjectInterface
{
  public:
    volatile int unk18;
    char unk1C[12];
    void *unk28;
    char unk2C;
    GASObject(GASEnvironment *) throw();
    virtual ~GASObject() throw();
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
    void FUN_0099ADF0() throw();
    void FUN_00920440(GASEnvironment *, GASObject *) throw();
};
// Constructs an object and initializes its reference from the environment.
// FUNCTION: 0x0099CCA0
GASObject::GASObject(GASEnvironment *env) throw()
{
    unk18 = 0;
    ((GASValue *)unk1C)->FUN_00980BA0(0, 0);
    unk28 = 0;
    unk2C = 0;
    FUN_0099ADF0();
    GASEnvironment *p = (GASEnvironment *)((char *)env + 0x78);
    typedef void(__thiscall * Lookup)(void *, GASObject **, int);
    ((Lookup)FUN_00939640)(*(void **)((char *)env + 0x78), (GASObject **)&env, 1);
    ((GASObject *)((char *)this + 0x10))->FUN_00920440(p, (GASObject *)env);
    if (env)
        ((GRefCountBaseImpl *)env)->Release();
}
