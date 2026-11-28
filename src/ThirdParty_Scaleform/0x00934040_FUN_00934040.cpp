// FLAGS: /O2 /Ob1 /Oy /GS- /EHsc /Gy /GF /MT /GR
template <class T> class __declspec(novtable) GFxLogBase;
#include "GASFnCall.h" // verified class header (tools/adopt.py)
struct GFxHolder
{
    virtual void f();
    virtual bool test();
};
struct ValueOps
{
    void FUN_00983360();
    bool FUN_00980F10(int);
    void FUN_00980CD0(GASFnCall *, int) throw();
};
void __fastcall FUN_00980BA0(State *, void *, void *, unsigned char);
void __fastcall FUN_00980BF0(State *);
void __fastcall FUN_00980CD0(GASValue *, void *, GASFnCall *, int);
bool __fastcall FUN_00980F10(GASValue *, void *, int);
void __cdecl FUN_009333D0(GFxHolder *, const char *, ...);
__forceinline GASFnCall::GASFnCall(int r, GASValue *o, unsigned int h, int a, int b) throw() : unk04(r), unk08((int)o)
{
    unk0C.FUN_00980BA0(0, 0);
    unk18 = h;
    unk1C = a;
    unk20 = b;
}
__forceinline GASFnCall::~GASFnCall()
{
    unk0C.FUN_00980BF0();
}

// Invokes a function value and reports a non-function invocation.
// FUNCTION: 0x00934040
bool FUN_00934040(GASValue *value, GASValue *result, void *object, GFxHolder *holder, int a, int b, int c)
{
    GASValue local;
    value->FUN_00983020(&local, (unsigned)holder);
    if (result)
    {
        ((ValueOps *)result)->FUN_00983360();
        *(char *)result = 0;
    }
    if (((ValueOps *)&local)->FUN_00980F10(0))
    {
        {
            int storage[9];
            GASFnCall *call = (GASFnCall *)storage;
            call->GASFnCall::GASFnCall((int)result, (GASValue *)object, (unsigned)holder, a, b);
            ((ValueOps *)&local)->FUN_00980CD0(call, c);
            call->GASFnCall::~GASFnCall();
        }
        FUN_00980BF0((State *)&local);
        return true;
    }
    if (holder && holder->test())
        FUN_009333D0(holder, "Error: Invoked method is not a function\n");
    FUN_00980BF0((State *)&local);
    return false;
}
