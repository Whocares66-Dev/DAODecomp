#include "gfx/GMemory.h"
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x009A3E80_FUN_009A3E80.cpp
// Candidate for 0x009A3E80 FUN_009A3E80. Check: python tools/daocheck.py <this
// file> Put the declarations it needs above (classes, callees, globals), then
// the function.

struct State;

void __fastcall FUN_00980BF0(State *state);

// Scaleform: GFxTextParagraphFormat, base at offset 0 of the GAS prototype.
class GFxTextParagraphFormat
{
  public:
    virtual ~GFxTextParagraphFormat();
    int pad[3];
};

class GASObject : public GASObjectInterface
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
};
class GASTextFormatObject : public GFxTextParagraphFormat, public GASObject
{
  public:
    virtual ~GASTextFormatObject() throw();
    virtual bool SetMember(GASEnvironment *, const GASValue &, const GASValue &, const GASPropFlags &);
    virtual bool SetMember(GASEnvironment *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual bool GetMember(GASEnvironment *, const GASValue &, GASValue *);
    virtual bool GetMember(GASEnvironment *, const GASString &, GASValue *);
    virtual bool FindMember(GASStringContext *, const GASString &, GASMember *);
    virtual bool DeleteMember(GASStringContext *, const GASString &);
    virtual bool SetMemberFlags(GASStringContext *, const GASString &, unsigned char);
    virtual bool HasMember(GASStringContext *, const GASString &, bool);
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
    virtual void vf15();
    char unk18[0x70];
};

// Buffer at +0xA0: data pointer at +0, one method (ret 4).
struct GASBuffer
{
    void *data;
    void FUN_00924580(int);
};

template <class A, class B> class GASPrototype : public A
{
  public:
    virtual ~GASPrototype() throw();
    char unk88[0xc];
    char unk94[0xc];
    GASBuffer *unkA0;
};

// FUNCTION: 0x009A3E80 GASPrototype<GASTextFormatObject,GASEnvironment>::~GASPrototype
template <class A, class B> GASPrototype<A, B>::~GASPrototype() throw()
{
    GASBuffer *buf = this->unkA0;
    if (buf != 0)
    {
        buf->FUN_00924580(0);
        if (buf->data != 0)
        {
            GMemory::Free(buf->data);
        }
        GMemory::Free(buf);
    }
    FUN_00980BF0((State *)this->unk94);
    FUN_00980BF0((State *)this->unk88);
}

template GASPrototype<GASTextFormatObject, GASEnvironment>::~GASPrototype();
