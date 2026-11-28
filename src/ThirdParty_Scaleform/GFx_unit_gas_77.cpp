#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x009C34D0_FUN_009C34D0.cpp
struct Holder
{
    int unk0;
    void FUN_00924F90();
};
struct State
{
    int unk0, unk4, unk8;
};
void __fastcall FUN_00980BF0(State *);
struct Table
{
    void FUN_00926390();
};
struct GASObject : GRefCountBaseImpl, GASObjectInterface
{
    virtual void vf1();
    virtual void vf2();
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
    virtual void vf18();
    virtual void vf19();
    Holder unk18;
    State unk1C;
    Table *unk28;
    int unk2C;
    virtual ~GASObject() throw();
};
inline GASObject::~GASObject() throw()
{
    Table *p = unk28;
    if (p)
    {
        p->FUN_00926390();
        GMemory::Free(p);
    }
    FUN_00980BF0(&unk1C);
    unk18.FUN_00924F90();
}
struct GASDate : GASObject
{
    int pad30[12];
    State unk60;
    State unk6C;
};
struct GASEnvironment;
struct DateTable
{
    void *unk0;
    void FUN_00924580(int);
};
template <class T, class E> struct GASPrototype : T
{
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
    DateTable *unk78;
    virtual ~GASPrototype() throw();
    virtual void vf1();
    virtual void vf2();
    virtual void vf18();
    virtual void vf19();
};
// Releases date prototype state and destroys its base object.
// FUNCTION: 0x009C34D0
template <> GASPrototype<GASDate, GASEnvironment>::~GASPrototype() throw()
{
    DateTable *p = unk78;
    if (p)
    {
        p->FUN_00924580(0);
        if (p->unk0)
            GMemory::Free(p->unk0);
        GMemory::Free(p);
    }
    FUN_00980BF0(&unk6C);
    FUN_00980BF0(&unk60);
}
