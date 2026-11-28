#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
struct Object;
struct Dispatch
{
    void *unk0;
    void(__fastcall *release)(Object *, int);
};
struct Object
{
    int unk0, unk4;
    Dispatch *unk8;
};
struct FUN_0097B320_t
{
    int refs;
    void ReleasePair();
};
struct Ref
{
    int refs;
};
struct Table;
void __fastcall FUN_00926390(Table **);
struct State
{
    int a, b, c;
};
void __fastcall FUN_00980BF0(State *);
struct Holder
{
    Table *t;
    void FUN_00924F90();
};
#include "GRefCountBaseImpl.h"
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
    Table **unk28;
    int unk2c;
    virtual ~GASObject() throw()
    {
        Table **p = unk28;
        if (p)
        {
            FUN_00926390(p);
            GMemory::Free(p);
        }
        FUN_00980BF0(&state);
        holder.FUN_00924F90();
    }
};
struct GASTransformObject : GASObject
{
    Ref *unk30;
    int unk34;
    FUN_0097B320_t *unk38;
    Object *unk3c, *unk40, *unk44;
    void FUN_009C41A0();
};
// Releases owned objects and associated state.
// FUNCTION: 0x009C41A0
void GASTransformObject::FUN_009C41A0()
{
    if (unk44)
        unk44->unk8->release(unk44, 0);
    if (unk40)
        unk40->unk8->release(unk40, 0);
    if (unk3c)
        unk3c->unk8->release(unk3c, 0);
    FUN_0097B320_t *p = unk38;
    if (p && --p->refs <= 0)
    {
        p->ReleasePair();
        GMemory::Free(p);
    }
    Ref *r = unk30;
    if (r && --r->refs == 0)
        GMemory::Free(r);
    GASObject::~GASObject();
}
