#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x009A4A90_FUN_009A4A90.cpp
struct Holder
{
    void *t;
    void FUN_00924F90();
};
struct State
{
    int unk0, unk4, unk8;
};
void __fastcall FUN_00980BF0(State *);
struct Entry
{
    void FUN_00926390();
};
struct Array
{
    void *data;
    void FUN_009A4940(int);
};
struct GASObject : GRefCountBaseImpl, GASObjectInterface
{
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
    Holder holder;
    State state;
    Entry *unk28;
    int unk2C;
    virtual ~GASObject() throw()
    {
        Entry *p = unk28;
        if (p)
        {
            p->FUN_00926390();
            GMemory::Free(p);
        }
        FUN_00980BF0(&state);
        holder.FUN_00924F90();
    }
};
struct GASAsBroadcaster
{
    GASObject object;
    Array array;
    ~GASAsBroadcaster() throw();
};
// Clears and frees the broadcaster array, then destroys its GASObject base.
// FUNCTION: 0x009A4A90
GASAsBroadcaster::~GASAsBroadcaster() throw()
{
    array.FUN_009A4940(0);
    if (array.data)
        GMemory::Free(array.data);
}
