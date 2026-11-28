#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#include "gfx/GMemory.h"
#include "gfx/GRefCount.h"

// From src/ThirdParty_Scaleform/0x00929A10_FUN_00929A10.cpp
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
    void FUN_009200A0(int **, void *);
};
class GASTextFieldObject : public GASObject
{
  public:
    int unk30, unk34, unk38;
    GASTextFieldObject(int **, int) throw();
};
struct State
{
    void *object;
    int pad[2];
    void FUN_00980BA0(void *, unsigned char);
    void FUN_00980C30(unsigned char);
};
template <class T, class U> class GASPrototype : public T
{
  public:
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
    State unk3c;
    State unk48;
    int unk54;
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
// destructor runs after (inlined in the scalar deleting destructor at 0x0092F8C0).
template <class T, class U> GASPrototype<T, U>::~GASPrototype() throw()
{
    ProtoInterfaces *p = (ProtoInterfaces *)unk54;
    if (p)
    {
        p->FUN_00924580(0);
        if (p->table)
            GMemory::Free(p->table);
        GMemory::Free(p);
    }
    FUN_00980BF0(&unk48);
    FUN_00980BF0(&unk3c);
}
typedef void(__thiscall *DispatchFn)(GASObjectInterface *, int **, void *, void *, void *);
class GASEnvironment;
// Initializes the text field prototype and installs its object value.
// FUNCTION: 0x00929A10
template <>
GASPrototype<GASTextFieldObject, GASEnvironment>::GASPrototype(int **context, int arg, int *value) throw()
    : GASTextFieldObject(context, arg)
{
    unk3c.FUN_00980BA0(0, 2);
    unk3c.FUN_00980C30(1);
    unk48.FUN_00980BA0(0, 2);
    unk48.FUN_00980C30(1);
    unk54 = 0;
    GASValue temp;
    temp.GASValue::GASValue(*reinterpret_cast<const GASFunctionRef *>(value));
    FUN_009200A0(context, &temp);
    if (temp.type >= 5)
        temp.FUN_00983360();
    int **c = context;
    char *object = (char *)unk3c.object;
    context = (int **)((char *)object + 0x10);
    void *name = (char *)*c + 0x11c;
    *(unsigned char *)&arg = 3;
    DispatchFn &method = *(DispatchFn *)(*(char **)((char *)object + 0x10) + 0x30);
    method((GASObjectInterface *volatile &)context, c, name, &temp.GASValue::GASValue(this), &arg);
    if (temp.type >= 5)
        temp.FUN_00983360();
}
