// From src/ThirdParty_Scaleform/0x0096CE50_FUN_0096CE50.cpp
#include "GFxResource.h"
#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)
#include "GFxLogBase.h"        // verified class header (tools/adopt.py)
// Isolate legacy dependency declarations duplicated by this header.
#define GArrayDataBase GASEnvironmentArrayDataBase
#define GFxLogConstants GASEnvironmentLogConstants
#define GFxLogBase GASEnvironmentLogBase
#include "GASEnvironment.h" // verified class header (tools/adopt.py)
#undef GFxLogBase
#undef GFxLogConstants
#undef GNewOverrideBase
#undef GArrayDataBase
// The interface header carries a minimal environment declaration of its own.
#define GASEnvironment GASObjectInterfaceEnvironment
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#undef GASEnvironment

class GFxCharacter : public GRefCountBaseImpl, public GFxLogBase<GFxCharacter>
{
  public:
    char pad14[0x58];
    virtual ~GFxCharacter() throw();
};
class GFxASCharacter : public GFxCharacter, public GASObjectInterface
{
  public:
    virtual bool SetMember(GASObjectInterfaceEnvironment *, const GASString &, const GASValue &, const GASPropFlags &);
    char pad74[0x24];
    virtual ~GFxASCharacter() throw();
};
struct Context
{
    int FUN_00965460();
    void FUN_009665D0(Context *);
};
int __fastcall FUN_009654D0(int *);
class FUN_00964ED0
{
  public:
    ~FUN_00964ED0();
};
struct RefObj
{
    char pad[12];
    int refs;
    void FUN_009802B0();
};
struct RefHolder
{
    RefObj *p;
    ~RefHolder() throw()
    {
        if (p && --p->refs == 0)
            p->FUN_009802B0();
    }
};
struct GFxCharacterHandle
{
    int refs;
    ~GFxCharacterHandle();
};
struct PairPtr
{
    GFxCharacterHandle *p;
    ~PairPtr() throw()
    {
        GFxCharacterHandle *q = p;
        if (q && --q->refs <= 0)
        {
            q->~GFxCharacterHandle();
            GMemory::Free(q);
        }
    }
};
__forceinline void release(void *p)
{
    if (p)
        (*(void(__fastcall **)(void *, unsigned))(*(char **)((char *)p + 8) + 4))(p, 0);
}
struct Ptr
{
    void *p;
    ~Ptr() throw()
    {
        release(p);
    }
};
struct Node
{
    Node *next;
    Node *prev;
    int refs;
    char pad[16];
    void *p;
};
struct ArrayData
{
    void *data;
    int count, capacity;
    void FUN_0096A4B0(unsigned);
    ~ArrayData() throw()
    {
        FUN_0096A4B0(0);
        if (data)
            GMemory::Free(data);
    }
};
template <class T> struct GArrayDataBase
{
    char pad[12];
    void Clear();
    ~GArrayDataBase() throw()
    {
        Clear();
    }
};
struct ResourcePtr
{
    GFxResource *p;
    ~ResourcePtr() throw()
    {
        if (p)
            p->Release();
    }
};
struct Holder
{
    RefObj *p;
    ~Holder() throw()
    {
        if (p && --p->refs == 0)
            p->FUN_009802B0();
    }
};
class GFxSprite : public GFxASCharacter
{
  public:
    ResourcePtr resource;
    int unk9c;
    void *unka0;
    ArrayData array;
    char padb0[8];
    GArrayDataBase<void *> other;
    GASEnvironment environment;
    char pad1a8[4];
    Node *node;
    Ptr ptr1b0, ptr1b4;
    int unk1b8;
    PairPtr pair;
    int unk1c0;
    Holder *holder;
    virtual ~GFxSprite() throw();
    virtual bool SetMember(GASObjectInterfaceEnvironment *, const GASValue &, const GASValue &, const GASPropFlags &);
    virtual bool GetMember(GASObjectInterfaceEnvironment *, const GASValue &, GASValue *);
    virtual bool GetMember(GASObjectInterfaceEnvironment *, const GASString &, GASValue *);
    virtual bool FindMember(GASStringContext *, const GASString &, GASMember *);
    virtual bool DeleteMember(GASStringContext *, const GASString &);
    virtual bool SetMemberFlags(GASStringContext *, const GASString &, unsigned char);
    virtual void VisitMembers(GASStringContext *, MemberVisitor *, unsigned int) const;
    virtual bool HasMember(GASStringContext *, const GASString &, bool);
    virtual bool SetMemberRaw(GASStringContext *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
    virtual void vf15();
};
// Cleans up sprite relationships and owned resources.
// FUNCTION: 0x0096CE50
GFxSprite::~GFxSprite() throw()
{
    Context *self = (Context *)this;
    if (self->FUN_00965460())
        self->FUN_009665D0(0);
    Context *parent = (Context *)FUN_009654D0((int *)this);
    if (parent)
        parent->FUN_009665D0(0);
    if (node)
    {
        --node->refs;
        if (!node->refs)
        {
            Node *n = node;
            n->next->prev = n->prev;
            n->prev->next = n->next;
            Node *p = node;
            if (p)
            {
                release(p->p);
                GMemory::Free(p);
            }
        }
    }
    ((FUN_00964ED0 *)this)->~FUN_00964ED0();
    GMemory::Free(unka0);
    Holder *h = holder;
    if (h)
    {
        RefObj *q = h->p;
        if (--q->refs == 0)
            q->FUN_009802B0();
        GMemory::Free(h);
    }
}
