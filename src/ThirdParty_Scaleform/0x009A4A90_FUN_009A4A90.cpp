#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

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
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual bool vf13(GASEnvironment *, char *, GASValue *);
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
