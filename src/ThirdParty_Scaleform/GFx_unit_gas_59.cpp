#include <windows.h>
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x009B9A70_FUN_009B9A70.cpp
struct State
{
    int pad[3];
};
void __fastcall FUN_00980BF0(State *);
void __fastcall FUN_00924F90(void *);
void __fastcall FUN_00926390(void *);
struct Ref
{
    int unk0, unk4;
    LONG count;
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
    int unk18;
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
        FUN_00924F90(&unk18);
    }
};
class GASSoundObject
{
  public:
    GASObject object;
    Ref *unk30;
    int unk34;
    ~GASSoundObject() throw();
};
// Releases the sound reference and destroys the object.
// FUNCTION: 0x009B9A70
GASSoundObject::~GASSoundObject() throw()
{
    Ref *p = unk30;
    if (InterlockedExchangeAdd(&p->count, -1) - 1 == 0)
        GMemory::Free(p);
}
