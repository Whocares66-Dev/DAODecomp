#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x009A2C50_FUN_009A2C50.cpp
class GFxTextFormat
{
  public:
    ~GFxTextFormat() throw();
    char pad[0x2c];
};
struct State
{
    char pad[12];
};
void __fastcall FUN_00980BF0(State *);
struct Holder
{
    int unk0;
    void FUN_00924F90();
};
void __fastcall FUN_00926390(void *);
class GFxTextParagraphFormat : public GRefCountBaseImpl
{
  public:
    void FreeTabStops();
    virtual ~GFxTextParagraphFormat() throw()
    {
        FreeTabStops();
    }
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
    void *unk28;
    char pad2C[4];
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
    void FUN_009A2C50();
};
// Destroys the contained text formats and releases the object resources.
// FUNCTION: 0x009A2C50
void GASObject::FUN_009A2C50()
{
    ((GFxTextParagraphFormat *)((char *)this + 0x5c))->GFxTextParagraphFormat::~GFxTextParagraphFormat();
    ((GFxTextFormat *)((char *)this + 0x30))->GFxTextFormat::~GFxTextFormat();
    this->GASObject::~GASObject();
}
