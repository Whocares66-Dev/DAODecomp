struct RefObj
{
    int pad[3];
    int refCount;
    void FUN_009802B0() throw();
    void Release() throw()
    {
        refCount -= 1;
        if (refCount == 0)
        {
            FUN_009802B0();
        }
    }
};

struct FUN_009804B0Receiver
{
    int FUN_009804B0(const char *text) throw();
};

struct Obj78
{
    int pad[0x23c / 4];
    FUN_009804B0Receiver recv;
};

struct GFxHolder;

struct State
{
    int pad[3];
    bool FUN_00980ED0(int param) throw();
};

void __fastcall FUN_00980BF0(State *state) throw();

struct GASValue
{
    unsigned char type;
    unsigned char pad1;
    unsigned char pad2;
    unsigned char pad3;
    int pad[3];

    GASValue() throw()
    {
        type = 0;
    }
    ~GASValue() throw()
    {
        if (type >= 5)
        {
            FUN_00983360();
        }
    }

    GASValue *FUN_00983020(GASValue *dst, unsigned int flags) throw();
    int FUN_00983240(int param) throw();
    void FUN_00983360() throw();
};

struct GFxHolder
{
    int pad[0x78 / 4];
    Obj78 *obj78;

    bool FUN_0093D7E0(RefObj **a, GASValue *b, int c, void **d, GASValue *e, int f) throw();
};

void __cdecl FUN_009333D0(GFxHolder *holder, const char *format, ...) throw();
bool FUN_009376C0(GASValue *value, GASValue *result, void *object, GFxHolder *holder, int a, int b,
                  const char *c) throw();

// Resolves and invokes a named method.
// FUNCTION: 0x0093DC70
bool FUN_0093DC70(const char *methodName, GASValue *result, void *object, GFxHolder *holder, int a, int b)
{
    if (!methodName || *methodName == '\0')
    {
        return false;
    }

    void *local10 = 0;
    GASValue local30;
    GASValue local20;

    Obj78 *obj = holder->obj78;
    RefObj *refObj = (RefObj *)obj->recv.FUN_009804B0(methodName);
    refObj->refCount += 1;

    bool notFound = !holder->FUN_0093D7E0(&refObj, &local30, 0, &local10, &local20, 0);
    refObj->Release();

    if (notFound)
    {
        FUN_009333D0(holder, "Error: Can't find method '%s' to invoke.\n", methodName);
        return false;
    }

    State state;
    local30.FUN_00983020((GASValue *)&state, (unsigned int)holder);
    if (state.FUN_00980ED0(0))
    {
        FUN_009333D0(holder, "Error: Invoked method '%s' is not a function\n", methodName);
        FUN_00980BF0(&state);
        return false;
    }

    if (local20.type == 7 || local20.type == 6)
    {
        object = (void *)local20.FUN_00983240((int)holder);
    }
    else if (local10 != 0)
    {
        object = (char *)local10 + 0x6c;
    }

    bool ok = FUN_009376C0(&local30, result, object, holder, a, b, methodName);
    FUN_00980BF0(&state);
    return ok;
}
