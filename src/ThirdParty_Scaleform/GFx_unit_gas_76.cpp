#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#include "gfx/GMemory.h"
#include "gfx/GRefCount.h"

// From src/ThirdParty_Scaleform/0x009C3030_FUN_009C3030.cpp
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
    GASObject(int) throw();
    void vfunction16(void *, void *);
};
class GASDate : public GASObject
{
  public:
    int pad3[12];
    GASDate(int **c, int &a) throw() : GASObject(0)
    {
        ((GASObject *)((char *)this + 0x10))->GASObject::vfunction16(c, (void *)a);
    }
};
GASValue *__fastcall FUN_00982B90(GASValue *, void *, GASObject *);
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
    virtual void vf18();
    virtual void vf19();
    State unk60;
    State unk6C;
    int unk78;
    GASPrototype(int **, int, int *) throw();
    virtual ~GASPrototype() throw();
};
struct ProtoInterfaces
{
    void *table;
    void FUN_00924580(int);
};
void __fastcall FUN_00980BF0(State *);
// Frees the interface table and drops both constructor references; the base
// destructor runs after (out of line at 0x009C34D0).
template <class T, class U> GASPrototype<T, U>::~GASPrototype() throw()
{
    ProtoInterfaces *p = (ProtoInterfaces *)unk78;
    if (p)
    {
        p->FUN_00924580(0);
        if (p->table)
            GMemory::Free(p->table);
        GMemory::Free(p);
    }
    FUN_00980BF0(&unk6C);
    FUN_00980BF0(&unk60);
}
typedef void(__thiscall *DispatchFn)(GASObjectInterface *, int **, void *, void *, void *);
class GASEnvironment;
bool __fastcall FUN_009C2C20(char *, void *, int **, Arg);
// Initializes the date prototype and installs its object value.
// FUNCTION: 0x009C3030
template <>
GASPrototype<GASDate, GASEnvironment>::GASPrototype(int **context, int arg, int *value) throw() : GASDate(context, arg)
{
    unk60.FUN_00980BA0(0, 2);
    unk60.FUN_00980C30(1);
    unk6C.FUN_00980BA0(0, 2);
    unk6C.FUN_00980C30(1);
    unk78 = 0;
    GASValue temp;
    temp.GASValue::GASValue(*reinterpret_cast<const GASFunctionRef *>(value));
    Arg a;
    a.value = &temp;
    FUN_009C2C20((char *)this, &temp, context, a);
    if (temp.type >= 5)
        temp.FUN_00983360();
    int **c = context;
    char *object = (char *)unk60.object;
    GASObjectInterface *iface = (GASObjectInterface *)((char *)object + 0x10);
    void *name = (char *)*c + 0x11c;
    *(unsigned char *)&arg = 3;
    DispatchFn &method = *(DispatchFn *)(*(char **)((char *)object + 0x10) + 0x30);
    method((GASObjectInterface *volatile &)iface, c, name,
           ((GASValue * (__thiscall *)(GASValue *, GASObject *)) FUN_00982B90)(&temp, this), &arg);
    if (temp.type >= 5)
        temp.FUN_00983360();
}
