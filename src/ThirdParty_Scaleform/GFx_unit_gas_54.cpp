#include <windows.h>
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x009B86C0_FUN_009B86C0.cpp
struct State
{
    char pad[12];
};
void __fastcall FUN_00980BF0(State *);
struct Holder
{
    int unk0;
    void FUN_00924F90();
};
void __fastcall FUN_00926390(void *);
class GASObject : public GRefCountBaseImpl, public GASObjectInterface
{
  public:
    virtual void vf1();
    virtual void vf2();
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
    Holder unk18;
    State unk1C;
    void *unk28;
    int unk2C;
    virtual ~GASObject() throw()
    {
        void *p = unk28;
        if (p)
        {
            FUN_00926390(p);
            GMemory::Free(p);
        }
        FUN_00980BF0(&unk1C);
        unk18.FUN_00924F90();
    }
};
struct GASValue;
template <class T> class GArrayDataBase
{
  public:
    T *data;
    unsigned size, capacity;
    void Clear();
    __forceinline ~GArrayDataBase() throw()
    {
        Clear();
    }
};
struct RefData
{
    int unk0, unk4;
    volatile LONG refs;
};
struct RefPtr
{
    RefData *p;
    static __forceinline void Release(RefData *q)
    {
        if (InterlockedExchangeAdd(&q->refs, -1) - 1 == 0)
            GMemory::Free(q);
    }
    __forceinline ~RefPtr() throw()
    {
        Release(p);
    }
};
class GASArrayObject : public GASObject
{
  public:
    virtual void vf1();
    virtual void vf2();
    virtual bool SetMember(GASEnvironment *, const GASValue &, const GASValue &, const GASPropFlags &);
    virtual bool SetMember(GASEnvironment *, const GASString &, const GASValue &, const GASPropFlags &);
    virtual bool GetMember(GASEnvironment *, const GASValue &, GASValue *);
    virtual bool DeleteMember(GASStringContext *, const GASString &);
    virtual void VisitMembers(GASStringContext *, MemberVisitor *, unsigned int) const;
    virtual bool HasMember(GASStringContext *, const GASString &, bool);
    virtual bool GetMemberRaw(GASStringContext *, const GASString &, GASValue *);
    virtual void vf15();
    void *unk30;
    GArrayDataBase<GASValue *> elements;
    RefPtr unk40;
    int unk44;
    void FUN_009B67F0(int);
    virtual ~GASArrayObject() throw();
};
// Clears the array and releases its resources.
// FUNCTION: 0x009B86C0
GASArrayObject::~GASArrayObject() throw()
{
    FUN_009B67F0(0);
}
