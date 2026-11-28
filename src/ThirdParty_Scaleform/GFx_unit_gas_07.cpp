#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x00939DF0_FUN_00939DF0.cpp
class GASObject : public GRefCountBaseImpl, public GASObjectInterface
{
  public:
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
    virtual bool SetMemberRaw(GASStringContext *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual bool HasMember(GASStringContext *, const GASString &, bool);
    virtual void VisitMembers(GASStringContext *, MemberVisitor *, unsigned int) const;
    virtual bool SetMemberFlags(GASStringContext *, const GASString &, unsigned char);
    virtual bool DeleteMember(GASStringContext *, const GASString &);
    virtual bool FindMember(GASStringContext *, const GASString &, GASMember *);
    virtual bool GetMember(GASEnvironment *, const GASString &, GASValue *);
    virtual bool GetMember(GASEnvironment *, const GASValue &, GASValue *);
    virtual bool SetMember(GASEnvironment *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual bool SetMember(GASEnvironment *, const GASValue &, const GASValue &, const GASPropFlags &);
    int pad[6];
    GASObject(int) throw();
};
class GASStringContext;
struct RefVTable
{
    void(__fastcall *unused)(void *, int);
    void(__fastcall *release)(void *, int);
};
struct RefObject
{
    int pad[2];
    RefVTable *vtable;
};
struct ClipState
{
    int unk30, unk34;
    __forceinline ClipState() : unk30(0), unk34(0)
    {
    }
};
class GASMovieClipObject : public GASObject
{
  public:
    virtual ~GASMovieClipObject() throw();
    virtual bool DeleteMember(GASStringContext *, const GASString &);
    virtual bool SetMemberRaw(GASStringContext *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual void vf15();
    ClipState state;
    GASMovieClipObject(GASStringContext *) throw();
    void vfunction16(GASStringContext *, GASObject *);
};
struct GASStringContext
{
    int pad[30];
    void *unk78;
};
void __fastcall FUN_00965B00(void *);
void __fastcall FUN_00939640(void *, void *, GASObject **, int);
// Constructs an object and initializes its prototype from the string context.
// FUNCTION: 0x00939DF0
GASMovieClipObject::GASMovieClipObject(GASStringContext *context) throw() : GASObject(0)
{

    FUN_00965B00(this);
    GASStringContext *p = (GASStringContext *)&context->unk78;
    ((void(__thiscall *)(void *, GASObject **, int))FUN_00939640)(context->unk78, (GASObject **)&context, 6);
    GASObject *object = (GASObject *)context;
    ((GASMovieClipObject *)((char *)this + 0x10))->GASMovieClipObject::vfunction16(p, object);
    if (object)
        ((RefObject *)object)->vtable->release(object, 0);
}
