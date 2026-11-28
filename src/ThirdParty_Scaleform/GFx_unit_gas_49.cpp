#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x009B5660_FUN_009B5660.cpp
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
