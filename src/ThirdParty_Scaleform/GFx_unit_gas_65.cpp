#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#include "gfx/GRefCount.h"

// From src/ThirdParty_Scaleform/0x009BBCD0_FUN_009BBCD0.cpp
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface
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
    int pad2[6];
    volatile int unk30;
    GASObject(int) throw();
};
class GASMovieClipLoader : public GASObject
{
  public:
    virtual ~GASMovieClipLoader() throw();
    GASMovieClipLoader(int) throw();
    void FUN_009BAD80(int);
};
// FUNCTION: 0x009BBCD0
GASMovieClipLoader::GASMovieClipLoader(int arg) throw() : GASObject(0)
{
    unk30 = 0;
    FUN_009BAD80(arg);
}
