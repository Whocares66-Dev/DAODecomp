#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

struct Holder
{
    void *unk0;
    void FUN_00924F90();
};
struct State
{
    int unk0, unk4, unk8;
};
void __fastcall FUN_00980BF0(State *);
struct RefObj
{
    int unk0, unk4, unk8, refCount;
    void FUN_009802B0();
};
struct Obj
{
    void FUN_00926390();
};
struct GASObject : GRefCountBaseImpl, GASObjectInterface
{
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
    Holder holder;
    State state;
    Obj *obj;
    int unk2C;
    RefObj *ref;
    virtual ~GASObject() throw()
    {
        Obj *p = obj;
        if (p)
        {
            p->FUN_00926390();
            GMemory::Free(p);
        }
        FUN_00980BF0(&state);
        holder.FUN_00924F90();
    }
    void FUN_009B5660();
};
// Releases the reference at +0x30 before destroying the GASObject subobject.
// FUNCTION: 0x009B5660
void GASObject::FUN_009B5660()
{
    RefObj *r = ref;
    if (--r->refCount == 0)
        r->FUN_009802B0();
    this->GASObject::~GASObject();
}
