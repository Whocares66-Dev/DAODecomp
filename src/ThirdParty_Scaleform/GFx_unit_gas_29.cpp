#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x009A2B70_FUN_009A2B70.cpp
extern "C" void _ReadWriteBarrier(void);

#pragma intrinsic(_ReadWriteBarrier)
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
    GASObject(int) throw();
    void FUN_00920440(GASEnvironment *, GASObject *);
    int pad18[6];
};
int **__fastcall FUN_0090F280(int **);
class GFxTextFormat : public GRefCountBaseImpl
{
  public:
    virtual ~GFxTextFormat() throw();
    int *unk10;
    int *unk14;
    volatile int unk18, unk1C;
    unsigned unk20;
    short unk24, unk26;
    char unk28, pad29;
    short unk2A;
    __forceinline GFxTextFormat() throw()
    {
        FUN_0090F280(&unk10);
        FUN_0090F280(&unk14);
        unk18 = 0;
        unk1C = 0;
        _ReadWriteBarrier();
        unk20 = 0xff000000;
        unk24 = 0;
        unk26 = 0;
        unk28 = 0;
        unk2A = 0;
        SetRefCountMode(1);
    }
};
class GFxTextParagraphFormat : public GRefCountBaseImpl
{
  public:
    virtual ~GFxTextParagraphFormat() throw();
    int unk10;
    short unk14, unk16, unk18, unk1A, unk1C, pad1E;
    int unk20, unk24;
    char unk28, pad29;
    short unk2A;
    __forceinline GFxTextParagraphFormat() throw()
    {
        unk10 = 0;
        unk14 = 0;
        unk16 = 0;
        unk18 = 0;
        unk1A = 0;
        unk1C = 0;
        unk20 = 0;
        unk24 = 0;
        unk28 = 0;
        unk2A = 0;
    }
};
class GASTextFormatObject : public GASObject
{
  public:
    virtual bool SetMember(GASEnvironment *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual ~GASTextFormatObject() throw();
    GFxTextFormat format;
    GFxTextParagraphFormat paragraph;
    GASTextFormatObject(GASEnvironment *, GASObject *) throw();
};
// Initializes the text and paragraph formats and associates the object with its
// environment.
// FUNCTION: 0x009A2B70
GASTextFormatObject::GASTextFormatObject(GASEnvironment *env, GASObject *obj) throw() : GASObject(0)
{
    ((GASObject *)((char *)this + 0x10))->FUN_00920440(env, obj);
}
