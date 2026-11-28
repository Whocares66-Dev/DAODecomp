#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#include "gfx/GRefCount.h"

// From src/ThirdParty_Scaleform/0x009297C0_FUN_009297C0.cpp
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface
{
  public:
    int pad2[6];
    GASObject(int) throw();
    void vfunction16(int, int);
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
};
class GASTextFieldObject : public GASObject
{
  public:
    volatile int unk30;
    int unk34;
    volatile int unk38;
    GASTextFieldObject(int, int) throw();
    virtual ~GASTextFieldObject();
};
// Initializes a text field object and its associated object state.
// FUNCTION: 0x009297C0
GASTextFieldObject::GASTextFieldObject(int a, int b) throw() : GASObject(0)
{
    unk30 = 0;
    unk34 = 0;
    unk38 = 0;
    ((GASObject *)((char *)this + 16))->GASObject::vfunction16(a, b);
}
