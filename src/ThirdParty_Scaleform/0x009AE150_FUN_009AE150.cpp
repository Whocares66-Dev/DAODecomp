#include "gfx/GRefCount.h"
#include <intrin.h>
#include "GASGlobalContext.h"   // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#pragma intrinsic(_ReadWriteBarrier)
class GASObject;
struct RefTarget
{
    void *unk0;
    void(__fastcall *unk4)(GASObject *, int);
};
struct GASStringContext;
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
    int pad18[6];
    GASObject(int) throw();
    void FUN_00920440(GASStringContext *, GASObject *);
};
struct GlobalLookup
{
    GPtr<GASObject> FUN_00939640(unsigned);
};
typedef GPtr<GASObject>(__thiscall *LookupObject)(GASGlobalContext *, unsigned);
struct GASStringContext
{
    GASGlobalContext *global;
};
struct Input
{
    int pad0[30];
    GASStringContext context;
};
void FUN_009A4920(GASStringContext *, GASObject *);
void FUN_009A42A0(Input *, GASObject *, GASObject *);
struct Zero
{
    int value;
    __forceinline Zero(int n) : value(n)
    {
    }
};
class GASStyleSheetObject : public GASObject
{
  public:
    virtual ~GASStyleSheetObject() throw();
    Zero unk30;
    GASStyleSheetObject(Input *) throw();
};
// Initializes the stylesheet object and its associated state.
// FUNCTION: 0x009AE150
GASStyleSheetObject::GASStyleSheetObject(Input *input) throw() : GASObject(0), unk30(0)
{
    GASObject *object = (GASObject *)((char *)this + 16);
    {
        GPtr<GASObject> ptr = ((GlobalLookup *)input->context.global)->FUN_00939640(0x21);
        _ReadWriteBarrier();
        object->GASObject::FUN_00920440(&input->context, ptr.GetPtr());
    }
    FUN_009A4920(&input->context, object);
    FUN_009A42A0(input, object, object);
}
