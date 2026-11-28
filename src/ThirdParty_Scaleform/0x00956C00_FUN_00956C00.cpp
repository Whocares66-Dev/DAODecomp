#include <new>
#define GASValue GASFnCallValue
#include "GASFnCall.h" // verified class header (tools/adopt.py)
#undef GASValue
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

// Storage stays with the caller if construction throws. VC8 otherwise emits
// an unwind handler for the standard placement delete.
namespace
{
enum InPlace
{
    inPlace
};
} // namespace
__forceinline void *operator new(size_t, void *storage, InPlace) throw()
{
    __assume(storage != 0); // MakeCall constructs in the caller's stack buffer.
    return storage;
}

struct Log;
struct GASObject;
struct ValueObjectAccess
{
    GASObject *FUN_00983120(Log *);
};
// This legacy dispatch view has a lookup at slot 6; it is not the full
// GASObjectInterface, whose vf13 lookup occupies slot 13.
struct LegacyLookupView
{
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual bool Lookup(GASEnvironment *, char *, GASValue *);
};
struct GASObject
{
    int pad0[4];
    char iface[8];
};
struct GASFnCall;
struct Wrapper
{
    int a, b, c;
    void FUN_00980CD0(GASFnCall *, int);
};
struct Stack
{
    GASValue *top;
    GASValue *bottom;
    void Pop2();
};
struct Object936F50
{
    void FUN_00936F50(const double *);
};
struct Log
{
    char pad0[8];
    Stack stack;
    char pad10[12];
    int unk1C;
    char pad20[0x58];
    void *unk78;
};
struct Movie
{
    char pad0[0x24];
    void *unk24;
    char pad28[0x8f8];
    struct Entry
    {
        unsigned cursor;
        char rest[44];
    } entries[3];
    char pad9b0[0x1c];
    char unk9CC;
    void FUN_00956C00(unsigned, unsigned);
};
void __fastcall FUN_00980BF0(State *);

__forceinline GASFnCall *MakeCall(GASFnCall *p, int a, GASValue *v, unsigned f, int d, int e)
{
    return ::new (p, inPlace) GASFnCall(a, (GASFnCallValue *)v, f, d, e);
}
bool FUN_009BF6E0(Movie *, unsigned, unsigned);
// Updates the mouse cursor through the movie's script or platform fallback.
// FUNCTION: 0x00956C00
void Movie::FUN_00956C00(unsigned a, unsigned b)
{
    typedef Log *(__thiscall * GetLog)(void *);
    Log *log = (*(GetLog **)unk24)[23](unk24);
    if (unk9CC && *(unsigned char *)((char *)log->unk78 + 0x294) == 1)
    {
        GASValue v;
        v.type = 0;
        void *p = log->unk78;
        void *obj = *(void **)((char *)p + 0x290);
        if (((GASObjectInterface *)((char *)obj + 0x10))->vf13((GASEnvironment *)&log->unk78, (char *)p + 0x7c, &v))
        {
            GASObject *result = ((ValueObjectAccess *)&v)->FUN_00983120(log);
            if (result)
            {
                GASValue v2;
                void *target = log->unk78;
                if (((LegacyLookupView *)result->iface)
                        ->Lookup((GASEnvironment *)log, (char *)target + 0x1f4, (v2.type = 0, &v2)))
                {
                    State state;
                    v2.FUN_00983020((GASValue *)&state, (unsigned)log);
                    if (state.a)
                    {
                        GASValue v3;
                        v3.type = 0;
                        double d = (double)a;
                        ((Object936F50 *)log)->FUN_00936F50(&d);
                        d = (double)b;
                        ((Object936F50 *)log)->FUN_00936F50(&d);
                        {
                            struct
                            {
                                int a, b, c, d, e, f, g, h, i;
                            } storage;
                            GASFnCall *call = (GASFnCall *)&storage;
                            ((Wrapper *)&state)
                                ->FUN_00980CD0(MakeCall(call, (int)&v3, &v, (unsigned)log, 2,
                                                        (log->stack.top - log->stack.bottom) + log->unk1C * 32 - 32),
                                               0);
                            call->GASFnCall::~GASFnCall();
                        }
                        log->stack.Pop2();
                        if (v3.type >= 5)
                            v3.FUN_00983360();
                    }
                    FUN_00980BF0(&state);
                }
                if (v2.type >= 5)
                    v2.FUN_00983360();
            }
        }
        if (v.type >= 5)
            v.FUN_00983360();
    }
    else if (b != entries[a].cursor)
        FUN_009BF6E0(this, a, b);
    entries[a].cursor = b;
}
