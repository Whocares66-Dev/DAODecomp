// From src/ThirdParty_Scaleform/0x009B8600_FUN_009B8600.cpp
#include "GRefCountBase.h"
namespace GlobalContextTypes
{
#include "GASGlobalContext.h"
}
using GlobalContextTypes::GASGlobalContext;
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
class GASObject;
struct GASStringContext;

class GASObject : public GRefCountBaseImpl, public GASObjectInterface
{
  public:
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
    virtual bool HasMember(GASStringContext *, const GASString &, bool);
    virtual void VisitMembers(GASStringContext *, MemberVisitor *, unsigned int) const;
    virtual bool DeleteMember(GASStringContext *, const GASString &);
    virtual bool GetMember(GASEnvironment *, const GASValue &, GASValue *);
    virtual bool SetMember(GASEnvironment *, const GASString &, const GASValue &, const GASPropFlags &);
    GASObject(GASObject *) throw();
    void FUN_00920440(GASStringContext *, GASObject *);
    virtual bool SetMember(GASEnvironment *, const GASValue &, const GASValue &, const GASPropFlags &);
    virtual bool GetMember(GASEnvironment *, const GASString &, GASValue *);
    virtual bool FindMember(GASStringContext *, const GASString &, GASMember *);
    virtual bool SetMemberFlags(GASStringContext *, const GASString &, unsigned char);
    virtual bool SetMemberRaw(GASStringContext *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual void vf15();
    int pad18[6];
};

int **__fastcall FUN_0090F280(int **);

struct RefCountOps
{
    void(__thiscall *addRef)(GRefCountBaseImpl *);
    void(__fastcall *release)(GRefCountBaseImpl *, int);
};

template <class T> class GPtr;
GPtr<GASObject> *__fastcall FUN_00939640(GASGlobalContext *, void *, GPtr<GASObject> *, unsigned);

struct GASStringContext
{
    struct Global : GASGlobalContext
    {
        GPtr<GASObject> FUN_00939640(unsigned type);
    } *global;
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

class GASArrayObject : public GASObject
{
  public:
    virtual bool SetMember(GASEnvironment *, const GASValue &, const GASValue &, const GASPropFlags &);
    virtual ~GASArrayObject() throw();
    GASArrayObject(GASStringContext *) throw();
    virtual bool SetMember(GASEnvironment *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual bool GetMember(GASEnvironment *, const GASValue &, GASValue *);
    virtual bool DeleteMember(GASStringContext *, const GASString &);
    virtual void VisitMembers(GASStringContext *, MemberVisitor *, unsigned int) const;
    virtual bool HasMember(GASStringContext *, const GASString &, bool);
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
    void *unk30;
    GArrayDataBase<GASValue *> elements;
    int *unk40;
    int recursionDepth;
};

// Constructs an empty array and sets its prototype from the string context.
// FUNCTION: 0x009B8600
GASArrayObject::GASArrayObject(GASStringContext *context) throw() : GASObject(0), unk30(0)
{
    FUN_0090F280(&unk40);
    recursionDepth = 0;

    GASObjectInterface *iface = this;
    reinterpret_cast<GASObject *>(iface)->FUN_00920440(context, context->global->FUN_00939640(2).GetPtr());
}
