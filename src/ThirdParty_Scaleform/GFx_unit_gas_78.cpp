#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#include "GRefCountBaseImpl.h"

// From src/ThirdParty_Scaleform/0x009C41A0_FUN_009C41A0.cpp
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
struct GFxCharacterHandle
{
    int refs;
    ~GFxCharacterHandle();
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

struct GASObject : GRefCountBaseImpl, GASObjectInterface
{
    virtual bool SetMember(GASEnvironment *, const GASValue &, const GASValue &, const GASPropFlags &);
    virtual bool SetMember(GASEnvironment *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual bool GetMember(GASEnvironment *, const GASValue &, GASValue *);
    virtual bool GetMember(GASEnvironment *, const GASString &, GASValue *);
    virtual bool FindMember(GASStringContext *, const GASString &, GASMember *);
    virtual bool DeleteMember(GASStringContext *, const GASString &);
    virtual bool SetMemberFlags(GASStringContext *, const GASString &, unsigned char);
    virtual void VisitMembers(GASStringContext *, MemberVisitor *, unsigned int) const;
    virtual bool HasMember(GASStringContext *, const GASString &, bool);
    virtual bool SetMemberRaw(GASStringContext *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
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
    GFxCharacterHandle *unk38;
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
    GFxCharacterHandle *p = unk38;
    if (p && --p->refs <= 0)
    {
        p->~GFxCharacterHandle();
        GMemory::Free(p);
    }
    Ref *r = unk30;
    if (r && --r->refs == 0)
        GMemory::Free(r);
    GASObject::~GASObject();
}
