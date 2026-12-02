template <class T> class __declspec(novtable) GFxLogBase;
#include "GASFnCall.h" // verified class header (tools/adopt.py)
struct FUN_00980F10Class
{
    bool FUN_00980F10(int);
};
struct Wrapper
{
    void FUN_00980CD0(const GASFnCall &, int);
    void FUN_00983360();
};
inline GASFnCall::~GASFnCall()
{
    unk0C.FUN_00980BF0();
}
struct Log
{
    virtual void unused();
    virtual bool enabled();
};
void FUN_009333D0(Log *, const char *);
// Invokes a value as a function, reporting an error when it is not callable.
// From src/ThirdParty_Scaleform/0x00934120_FUN_00934120.cpp
// FUNCTION: 0x00934120
bool FUN_00934120(GASValue *value, char *result, int a, Log *log, int b, int c, int d)
{
    State tmp;
    int storage[9];
    GASFnCall *call = (GASFnCall *)storage;
    value->FUN_00983020((GASValue *)&tmp, (unsigned)log);
    if (result)
    {
        ((Wrapper *)result)->FUN_00983360();
        *result = 0;
    }
    if (((FUN_00980F10Class *)&tmp)->FUN_00980F10(0))
    {
        ((Wrapper *)&tmp)->FUN_00980CD0(call->GASFnCall::GASFnCall((int)result, (GASValue *)a, (unsigned)log, b, c), d);
        call->GASFnCall::~GASFnCall();
        tmp.FUN_00980BF0();
        return true;
    }
    if (log && log->enabled())
        FUN_009333D0(log, "Error: Invoked method is not a function\n");
    tmp.FUN_00980BF0();
    return false;
}
