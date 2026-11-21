struct GFxHolder { virtual void f(); virtual bool test(); };
struct GASFnCall;
struct State { int a,b,c; void FUN_00980BA0(void*, unsigned char); void FUN_00980BF0(); };
struct GASValue {
 int a,b,c;
 GASValue* FUN_00983020(GASValue*, unsigned);
 void FUN_00983360();
 bool FUN_00980F10(int);
 void FUN_00980CD0(GASFnCall*, int) throw();
};
struct GASFnCall {
 GASValue* result;
 void* object;
 State state;
 GFxHolder* holder;
 int arg5, arg6;
 GASFnCall(GASValue* r, void* o, GFxHolder* h, int a, int b) throw();
 virtual ~GASFnCall() throw();
};
void __fastcall FUN_00980BA0(State*, void*, void*, unsigned char);
void __fastcall FUN_00980BF0(State*);
void __fastcall FUN_00980CD0(GASValue*, void*, GASFnCall*, int);
bool __fastcall FUN_00980F10(GASValue*, void*, int);
void __cdecl FUN_009333D0(GFxHolder*, const char*, ...);
inline GASFnCall::GASFnCall(GASValue* r, void* o, GFxHolder* h, int a, int b) throw() : result(r), object(o) { state.FUN_00980BA0(0, 0); holder=h; arg5=a; arg6=b; }
inline GASFnCall::~GASFnCall() throw() { state.FUN_00980BF0(); }
// Invokes a function value and reports a non-function invocation.
// FUNCTION: 0x00934040
bool FUN_00934040(GASValue* value, GASValue* result, void* object, GFxHolder* holder, int a, int b, int c) {
 GASValue local;
 value->FUN_00983020(&local, (unsigned)holder);
 if (result) { result->FUN_00983360(); *(char*)result=0; }
 if (local.FUN_00980F10(0)) {
  { GASFnCall call(result, object, holder, a, b);
  local.FUN_00980CD0(&call, c); }
  FUN_00980BF0((State*)&local);
  return true;
 }
 if (holder && holder->test()) FUN_009333D0(holder, "Error: Invoked method is not a function\n");
 FUN_00980BF0((State*)&local);
 return false;
}




