#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x009B5780_FUN_009B5780.cpp
class GASEnvironment;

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
struct Ref
{
    int pad[3];
    int count;
};
struct ContextData
{
    int pad[4];
    Ref *ref;
};
struct GASValue;
class GASStringObject : public GASObject
{
  public:
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
    Ref *volatile unk30;
    void FUN_009AC540(GASEnvironment *, GASValue *);
    virtual ~GASStringObject() throw();
    __forceinline GASStringObject(GASEnvironment *&env, GASObject *&obj) throw() : GASObject(0)
    {
        GASEnvironment *saved = env;
        Ref *r = (*(ContextData **)saved)->ref;
        unk30 = r;
        ++r->count;
        ((GASObject *)((char *)this + 0x10))->FUN_00920440(saved, obj);
        obj = (GASObject *)saved;
    }
};
struct State
{
    GASObject *object;
    int pad[2];
    void FUN_00980BA0(void *, unsigned char);
    void FUN_00980C30(unsigned char);
};

template <class T, class U> class GASPrototype : public T
{
  public:
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
    virtual void vf18();
    virtual void vf19();
    State unk34;
    State unk40;
    int unk4c;
    GASPrototype(GASEnvironment *, GASObject *, int *) throw();
    virtual ~GASPrototype() throw();
};
struct ProtoInterfaces
{
    void *table;
    void FUN_00924580(int);
};
void __fastcall FUN_00980BF0(State *);
// Frees the interface table and drops both constructor references; the base
// destructor runs after (inlined in the scalar deleting destructor at 0x009B5C10).
template <class T, class U> GASPrototype<T, U>::~GASPrototype() throw()
{
    ProtoInterfaces *p = (ProtoInterfaces *)unk4c;
    if (p)
    {
        p->FUN_00924580(0);
        if (p->table)
            GMemory::Free(p->table);
        GMemory::Free(p);
    }
    FUN_00980BF0(&unk40);
    FUN_00980BF0(&unk34);
}
typedef void(__thiscall *DispatchFn)(GASObjectInterface *, GASEnvironment *, void *, void *, void *);
// Initializes the string prototype and installs its object value.
// FUNCTION: 0x009B5780
template <>
GASPrototype<GASStringObject, GASEnvironment>::GASPrototype(GASEnvironment *context, GASObject *arg, int *value) throw()
    : GASStringObject(context, arg)
{
    unk34.FUN_00980BA0(0, 2);
    unk34.FUN_00980C30(1);
    unk40.FUN_00980BA0(0, 2);
    unk40.FUN_00980C30(1);
    unk4c = 0;
    GASValue temp;
    temp.GASValue::GASValue(*reinterpret_cast<const GASFunctionRef *>(value));
    FUN_009AC540((GASEnvironment *)arg, &temp);
    if (temp.type >= 5)
        temp.FUN_00983360();
    GASEnvironment *c = (GASEnvironment *)arg;
    char *object = (char *)unk34.object;
    arg = (GASObject *)(object + 0x10);
    void *name = (char *)*(int *)c + 0x11c;
    *(unsigned char *)&context = 3;
    DispatchFn &method = *(DispatchFn *)(*(char **)(object + 0x10) + 0x30);
    method((GASObjectInterface *volatile &)arg, c, name, &temp.GASValue::GASValue(this), &context);
    if (temp.type >= 5)
        temp.FUN_00983360();
}
