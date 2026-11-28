#include <windows.h>
#include "GRefCountBaseImpl.h"
#include "GFxLogBase.h"         // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x0092E220_FUN_0092E220.cpp
struct Table;
void __fastcall FUN_00926310(Table **);
struct State;
void __fastcall FUN_00991070(State *);
struct GRecord;
void FUN_00928AD0(GRecord *);
class RefObj
{
  public:
    char pad[12];
    int refs;
    void FUN_009802B0();
};
template <class T> class GArrayDataBase
{
  public:
    int a, b, c;
    void Clear();
};
struct Arr
{
    int a;
    RefObj *ref;
    GArrayDataBase<int> x, y;
};
struct Value
{
    unsigned char type;
    char pad[19];
    void FUN_00983360();
    ~Value() throw()
    {
        if (type >= 5)
            FUN_00983360();
    }
};
struct RefPtr
{
    RefObj *p;
    ~RefPtr() throw()
    {
        RefObj *q = p;
        if (--q->refs == 0)
            q->FUN_009802B0();
    }
};
struct StatePtr
{
    State *p;
    ~StatePtr() throw()
    {
        if (p)
        {
            void **vt = *(void ***)((char *)p + 8);
            ((void(__fastcall *)(State *, int))vt[1])(p, 0);
        }
    }
};
struct Shared
{
    char pad[8];
    volatile LONG refs;
};
struct SharedPtr
{
    Shared *p;
    ~SharedPtr() throw()
    {
        Shared *q = p;
        if (InterlockedExchangeAdd(&q->refs, -1) - 1 == 0)
            GMemory::Free(q);
    }
};
struct RecordPtr
{
    GRecord *p;
    bool own;
    ~RecordPtr() throw()
    {
        if (p)
        {
            if (own)
            {
                own = false;
                FUN_00928AD0(p);
            }
            p = 0;
        }
        own = false;
    }
};
class GFxCharacter : public GRefCountBaseImpl, public GFxLogBase<GFxCharacter>
{
  public:
    char pad[0x58];
    virtual ~GFxCharacter() throw();
};
class GFxASCharacter : public GFxCharacter, public GASObjectInterface
{
  public:
    char pad[0x28];
    virtual ~GFxASCharacter() throw();
};
class GFxEditTextCharacter : public GFxASCharacter
{
  public:
    StatePtr state;
    char pada0[0x10];
    RefPtr ref;
    Value val;
    SharedPtr shared;
    RecordPtr record;
    GRefCountBaseImpl count;
    int padE4;
    Arr *arr;
    StatePtr other;
    Table **table;
    virtual ~GFxEditTextCharacter() throw();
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
};
// Releases edit text state and owned resources.
// FUNCTION: 0x0092E220
GFxEditTextCharacter::~GFxEditTextCharacter() throw()
{
    Table **t = table;
    if (t)
    {
        FUN_00926310(t);
        GMemory::Free(t);
    }
    table = 0;
    FUN_00991070(state.p);
    Arr *a = arr;
    if (a)
    {
        a->y.Clear();
        a->x.Clear();
        RefObj *r = a->ref;
        if (--r->refs == 0)
            r->FUN_009802B0();
        GMemory::Free(a);
    }
}
