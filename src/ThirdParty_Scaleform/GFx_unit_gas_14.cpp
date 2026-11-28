#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x0096D020_FUN_0096D020.cpp
class GASStringContext;

class GASObject : public GRefCountBaseImpl, public GASObjectInterface
{
  public:
    GASObject(int) throw();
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
void __fastcall FUN_00965B00(void *);
struct ClipState
{
    int unk0, unk4;
    __forceinline ClipState() : unk0(0), unk4(0)
    {
    }
};
class GASMovieClipObject : public GASObject
{
  public:
    virtual bool SetMemberRaw(GASStringContext *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual bool DeleteMember(GASStringContext *, const GASString &);
    virtual ~GASMovieClipObject() throw();
    ClipState state;
    int unk38;
    void FUN_0096A1D0(GASStringContext *, GASObject *);
    void FUN_0096A440(int **, struct GASValue *);
    __forceinline GASMovieClipObject(int **context, int &arg) throw() : GASObject(0)
    {
        ((GASMovieClipObject *)((char *)this + 0x10))->FUN_0096A1D0((GASStringContext *)context, (GASObject *)arg);
        FUN_00965B00(this);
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
    State unk3c;
    State unk48;
    int unk54;
    GASPrototype(GASEnvironment &, int, int *) throw();
    virtual ~GASPrototype() throw();
    virtual void vf18();
    virtual void vf19();
};
struct ProtoInterfaces
{
    void *table;
    void FUN_00924580(int);
};
void __fastcall FUN_00980BF0(State *);
// Frees the interface table and drops both constructor references; the base
// destructor runs after (inlined in the scalar deleting destructor at 0x0096D4D0).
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
// Initializes the movie clip prototype and installs its object value.
// FUNCTION: 0x0096D020
template <>
GASPrototype<GASMovieClipObject, GASEnvironment>::GASPrototype(GASEnvironment &env, int arg, int *value) throw()
    : GASMovieClipObject((int **)&env, arg)
{
    int **context = (int **)&env;
    unk3c.FUN_00980BA0(0, 2);
    unk3c.FUN_00980C30(1);
    unk48.FUN_00980BA0(0, 2);
    unk48.FUN_00980C30(1);
    unk54 = 0;
    GASValue temp;
    temp.GASValue::GASValue(*reinterpret_cast<const GASFunctionRef *>(value));
    FUN_0096A440(context, &temp);
    if (temp.type >= 5)
        temp.FUN_00983360();
    int **c = context;
    char *object = (char *)unk3c.object;
    context = (int **)(object + 0x10);
    void *name = (char *)*c + 0x11c;
    *(unsigned char *)&arg = 3;
    DispatchFn &dispatch = *(DispatchFn *)(*(char **)(object + 0x10) + 0x30);

    dispatch((GASObjectInterface *volatile &)context, c, name, &temp.GASValue::GASValue(this), &arg);
    if (temp.type >= 5)
        temp.FUN_00983360();
}
