#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#include "gfx/GMemory.h"
#include "gfx/GRefCount.h"

// From src/ThirdParty_Scaleform/0x009B8980_FUN_009B8980.cpp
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
    virtual void VisitMembers(GASStringContext *, GASObjectInterface::MemberVisitor *, unsigned int) const;
    virtual bool HasMember(GASStringContext *, const GASString &, bool);
    virtual bool SetMemberRaw(GASStringContext *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
    virtual void vf15();
    int pad2[6];
};
class GASArrayObject : public GASObject
{
  public:
    virtual bool HasMember(GASStringContext *, const GASString &, bool);
    virtual bool SetMember(GASEnvironment *, const GASString &, const GASValue &, const GASPropFlags &);
    int pad30[6];
    GASArrayObject(int **, int) throw();
    virtual ~GASArrayObject() throw();
};
struct State
{
    void *object;
    int pad[2];
    void FUN_00980BA0(void *, unsigned char);
    void FUN_00980C30(unsigned char);
};
union Arg {
    GASValue *value;
    unsigned char type;
};
template <class T, class U> class GASPrototype : public T
{
  public:
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
    virtual void VisitMembers(GASStringContext *, GASObjectInterface::MemberVisitor *, unsigned int) const;
    virtual bool DeleteMember(GASStringContext *, const GASString &);
    virtual bool GetMember(GASEnvironment *, const GASValue &, GASValue *);
    virtual bool SetMember(GASEnvironment *, const GASValue &, const GASValue &, const GASPropFlags &);
    State unk48;
    State unk54;
    int unk60;
    GASPrototype(int **, int, int *) throw();
    virtual ~GASPrototype() throw();
    bool FUN_009C3800(int **, Arg);
};
typedef void(__thiscall *DispatchFn)(GASObjectInterface *, int **, void *, void *, void *);
class GASEnvironment;
struct Members
{
    void *table;
    void FUN_00924580(int);
};
void __fastcall FUN_00980BF0(State *);
// Releases the interface table and the constructor references (inlined in the
// exe's scalar deleting destructor at 0x009B9110).
template <class T, class U> GASPrototype<T, U>::~GASPrototype() throw()
{
    Members *p = (Members *)unk60;
    if (p)
    {
        p->FUN_00924580(0);
        if (p->table)
            GMemory::Free(p->table);
        GMemory::Free(p);
    }
    FUN_00980BF0(&unk54);
    FUN_00980BF0(&unk48);
}
// Initializes the array prototype and installs its object value.
// FUNCTION: 0x009B8980
template <>
GASPrototype<GASArrayObject, GASEnvironment>::GASPrototype(int **context, int arg, int *value) throw()
    : GASArrayObject(context, arg)
{
    unk48.FUN_00980BA0(0, 2);
    unk48.FUN_00980C30(1);
    unk54.FUN_00980BA0(0, 2);
    unk54.FUN_00980C30(1);
    unk60 = 0;
    GASValue temp;
    temp.GASValue::GASValue(*reinterpret_cast<const GASFunctionRef *>(value));
    Arg a;
    a.value = &temp;
    FUN_009C3800(context, a);
    if (temp.type >= 5)
        temp.FUN_00983360();
    int **c = context;
    char *object = (char *)unk48.object;
    context = (int **)((char *)object + 0x10);
    void *name = (char *)*c + 0x11c;
    *(unsigned char *)&arg = 3;
    DispatchFn &method = *(DispatchFn *)(*(char **)((char *)object + 0x10) + 0x30);
    method((GASObjectInterface *volatile &)context, c, name, &temp.GASValue::GASValue(this), &arg);
    if (temp.type >= 5)
        temp.FUN_00983360();
}
