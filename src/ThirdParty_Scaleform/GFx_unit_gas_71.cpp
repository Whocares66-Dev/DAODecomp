#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x009BDFE0_FUN_009BDFE0.cpp
struct State
{
    int unk0, unk4, unk8;
};
struct Holder
{
    int unk0;
    void FUN_00924F90();
};
struct Table;
void __fastcall FUN_00980BF0(State *);
void __fastcall FUN_00926390(Table **);
struct Storage
{
    void *unk0;
    void FUN_00924580(int);
};
class GASObject : public GRefCountBaseImpl, public GASObjectInterface
{
  public:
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
    Holder unk18;
    State unk1C;
    Table **unk28;
    int unk2C;
    virtual ~GASObject() throw()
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
};
class GASStageObject : public GASObject
{
};
struct GASEnvironment;
template <class T, class E> class GASPrototype : public T
{
  public:
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
    virtual void vf2();
    virtual void vf18();
    virtual void vf19();
    State unk30, unk3C;
    Storage *unk48;
    virtual ~GASPrototype() throw();
};
// Releases prototype state and its owned tables.
// FUNCTION: 0x009BDFE0 GASPrototype<GASStageObject,GASEnvironment>::~GASPrototype
template <class T, class E> GASPrototype<T, E>::~GASPrototype() throw()
{
    Storage *p = unk48;
    if (p)
    {
        p->FUN_00924580(0);
        if (p->unk0)
            GMemory::Free(p->unk0);
        GMemory::Free(p);
    }
    FUN_00980BF0(&unk3C);
    FUN_00980BF0(&unk30);
}
template class GASPrototype<GASStageObject, GASEnvironment>;
