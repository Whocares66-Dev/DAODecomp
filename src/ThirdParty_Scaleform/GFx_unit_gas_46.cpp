#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#include "gfx/GRefCount.h"

// From src/ThirdParty_Scaleform/0x009AEEE0_FUN_009AEEE0.cpp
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
    int pad[7];
};
class GASMovieClipLoader : public GASObject
{
  public:
    GASMovieClipLoader(int);
    virtual ~GASMovieClipLoader();
};
namespace
{
class LangBarLoader : public GASMovieClipLoader
{
  public:
    int unk34;
    int *unk38;
    LangBarLoader(int, int *, int);
    // Empty: the deleting destructor 0x009BBFB0 only runs ~GASMovieClipLoader.
    virtual ~LangBarLoader()
    {
    }
};
// Initializes the loader and its two associated values.
// FUNCTION: 0x009AEEE0
LangBarLoader::LangBarLoader(int a, int *b, int c) : GASMovieClipLoader(c), unk34(a), unk38(b)
{
}
} // namespace
