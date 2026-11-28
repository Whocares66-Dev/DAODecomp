#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x009BCFF0_FUN_009BCFF0.cpp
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
struct Table;
void __fastcall FUN_00926390(Table **);
struct GASObject : GRefCountBaseImpl, GASObjectInterface
{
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
    Table **unk28;
    int unk2C;
    virtual ~GASObject() throw();
};
inline GASObject::~GASObject() throw()
{
    Table **p = unk28;
    if (p)
    {
        FUN_00926390(p);
        GMemory::Free(p);
    }
    FUN_00980BF0(&unk1C);
    unk18.FUN_00924F90();
}
struct GASLoadVarsObject : GASObject
{
    virtual bool SetMember(GASEnvironment *, const GASString &, const GASValue &, const GASPropFlags &);
};
struct GASEnvironment;
struct Entries
{
    void *unk0;
    void FUN_00924580(int);
};
template <class T, class E> struct GASPrototype : T
{
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
    virtual void vf2();
    virtual void vf4();
    virtual void vf18();
    virtual void vf19();
    int pad30[4];
    State unk40;
    State unk4C;
    Entries *unk58;
    virtual ~GASPrototype() throw();
};
// Releases prototype state and destroys its base object.
// FUNCTION: 0x009BCFF0
template <> GASPrototype<GASLoadVarsObject, GASEnvironment>::~GASPrototype() throw()
{
    Entries *p = unk58;
    if (p)
    {
        p->FUN_00924580(0);
        if (p->unk0)
            GMemory::Free(p->unk0);
        GMemory::Free(p);
    }
    FUN_00980BF0(&unk4C);
    FUN_00980BF0(&unk40);
}
