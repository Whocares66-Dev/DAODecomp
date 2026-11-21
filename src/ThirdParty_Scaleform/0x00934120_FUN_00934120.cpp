struct State { int data[3]; };
void __fastcall FUN_00980BF0(State*);
struct GASValue { int data[3]; GASValue* FUN_00983020(GASValue*, unsigned); };
struct FUN_00980F10Class { bool FUN_00980F10(int); };
struct GASFnCall; struct Wrapper { void FUN_00980CD0(const GASFnCall&, int); void FUN_00983360(); };
struct GASFnCall { virtual ~GASFnCall() throw(); int pad[2]; State state; int rest[3]; GASFnCall(int, GASValue*, unsigned, int, int); };
inline GASFnCall::~GASFnCall() throw() { FUN_00980BF0(&state); }
struct Log { virtual void unused(); virtual bool enabled(); };
void FUN_009333D0(Log*, const char*);
// Invokes a value as a function, reporting an error when it is not callable.
// FUNCTION: 0x00934120
bool FUN_00934120(GASValue* value, char* result, int a, Log* log, int b, int c, int d) {
    GASValue tmp;
    int storage[9];
    value->FUN_00983020(&tmp, (unsigned)log);
    if (result) { ((Wrapper*)result)->FUN_00983360(); *result = 0; }
    if (((FUN_00980F10Class*)&tmp)->FUN_00980F10(0)) {
        ((Wrapper*)&tmp)->FUN_00980CD0(((GASFnCall*)storage)->GASFnCall::GASFnCall((int)result, (GASValue*)a, (unsigned)log, b, c), d);
        ((GASFnCall*)storage)->GASFnCall::~GASFnCall();
        FUN_00980BF0((State*)&tmp);
        return true;
    }
    if (log && log->enabled()) FUN_009333D0(log, "Error: Invoked method is not a function\n");
    FUN_00980BF0((State*)&tmp);
    return false;
}
