#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x009B8670_FUN_009B8670.cpp
class GASObject;
struct GASStringContext;

class GASObjectPrototypeInterface : public GASObjectInterface
{
  public:
    void FUN_00920440(GASStringContext *, GASObject *);
};

class GASObject : public GRefCountBase<GASObject>, public GASObjectPrototypeInterface
{
  public:
    GASObject(GASObject *) throw();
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

class GASArrayObject : public GASObject
{
  public:
    virtual bool HasMember(GASStringContext *, const GASString &, bool);
    virtual bool SetMember(GASEnvironment *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual ~GASArrayObject() throw();
    GASArrayObject(GASStringContext *, GASObject *) throw();
    void *unk30;
    GArrayDataBase<GASValue *> elements;
    int *unk40;
    int recursionDepth;
};

// Constructs an empty array and sets its prototype from the string context.
// FUNCTION: 0x009B8670
GASArrayObject::GASArrayObject(GASStringContext *context, GASObject *prototype) throw() : GASObject(0), unk30(0)
{
    FUN_0090F280(&unk40);
    recursionDepth = 0;
    GASObject::FUN_00920440(context, prototype);
}
