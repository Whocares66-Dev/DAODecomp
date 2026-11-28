#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x009CB070_FUN_009CB070.cpp
struct State
{
    int pad[3];
};
void __fastcall FUN_00980BF0(State *);
void __fastcall FUN_00926390(void *);
struct Holder
{
    void FUN_00924F90();
    int unk0;
};
struct Table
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
    virtual void vf18();
    virtual void vf19();
    Holder unk18;
    State unk1C;
    void *unk28;
    int unk2C;
    virtual ~GASObject() throw()
    {
        void *p = unk28;
        if (p)
        {
            FUN_00926390(p);
            GMemory::Free(p);
        }
        FUN_00980BF0(&unk1C);
        unk18.FUN_00924F90();
    }
};
class GASIme;
class GASEnvironment;
template <class T, class E> class GASPrototype : public GASObject
{
  public:
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
    State unk30;
    State unk3C;
    Table *unk48;
    virtual void vf18();
    virtual void vf19();
    virtual ~GASPrototype() throw();
};
// Releases prototype tables and inherited object resources.
// FUNCTION: 0x009CB070
template <> GASPrototype<GASIme, GASEnvironment>::~GASPrototype() throw()
{
    Table *p = unk48;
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
