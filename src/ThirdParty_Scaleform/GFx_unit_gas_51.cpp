// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GASGlobalContext.h"
#include "GASObjectInterface.h"
#include "GRefCountBaseImpl.h"

// From src/ThirdParty_Scaleform/0x009B8570_FUN_009B8570.cpp
class GASObject;
struct GASStringContext;

class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface
{
  public:
    GASObject(GASObject *) throw();
    void vfunction16(GASStringContext *, GASObject *);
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
    int pad18[6];
};

int **__fastcall FUN_0090F280(int **);

struct GASGlobalContext;

struct GASStringContext
{
    GASGlobalContext *global;
};

struct GASValue;
template <class T> class GArrayDataBase
{
  public:
    T *data;
    unsigned size;
    unsigned capacity;

    __forceinline GArrayDataBase() throw() : data(0), size(0), capacity(0)
    {
    }
};

class GFxHolder
{
  public:
    char pad[0x78];
    GASStringContext context;
    void *Forward();
    inline GPtr<GASObject> GetPrototype(GASBuiltinType typeArg) const
    {
        return context.global->GetPrototype(typeArg);
    }
};

class GASArrayObject : public GASObject
{
  public:
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
    virtual void VisitMembers(GASStringContext *, MemberVisitor *, unsigned int) const;
    virtual bool DeleteMember(GASStringContext *, const GASString &);
    virtual bool GetMember(GASEnvironment *, const GASValue &, GASValue *);
    virtual bool SetMember(GASEnvironment *, const GASValue &, const GASValue &, const GASPropFlags &);
    virtual bool HasMember(GASStringContext *, const GASString &, bool);
    virtual bool SetMember(GASEnvironment *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual ~GASArrayObject() throw();
    GASArrayObject(GFxHolder *) throw();
    void *unk30;
    GArrayDataBase<GASValue *> elements;
    int *unk40;
    int recursionDepth;
};

// Constructs an empty array and sets its prototype from the string context.
// FUNCTION: 0x009B8570
GASArrayObject::GASArrayObject(GFxHolder *holder) throw() : GASObject(0), unk30(holder->Forward())
{
    FUN_0090F280(&unk40);
    recursionDepth = 0;
    ((GASObject *)((char *)this + sizeof(GRefCountBaseImpl)))
        ->GASObject::vfunction16(&holder->context, holder->GetPrototype((GASBuiltinType)2));
}
