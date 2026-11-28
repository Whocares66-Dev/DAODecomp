#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x009AEB50_FUN_009AEB50.cpp
class GASObject : public GRefCountBaseImpl, public GASObjectInterface
{
  public:
    virtual ~GASObject() throw();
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
    int pad18[4];
    void *unk28;
};
void __fastcall FUN_00926390(void *);
void __fastcall FUN_00924F90(void *);
struct State;
void __fastcall FUN_00980BF0(State *);
void __fastcall FUN_009AEAE0(void *);
inline GASObject::~GASObject() throw()
{
    void *ptr = unk28;
    if (ptr)
    {
        FUN_00926390(ptr);
        GMemory::Free(ptr);
    }
    FUN_00980BF0((State *)((char *)this + 0x1c));
    FUN_00924F90((char *)this + 0x18);
}
// Destroys state at offset 0x30, then the GASObject base.
// FUNCTION: 0x009AEB50
void __fastcall FUN_009AEB50(GASObject *object)
{
    FUN_009AEAE0((char *)object + 0x30);
    object->GASObject::~GASObject();
}
