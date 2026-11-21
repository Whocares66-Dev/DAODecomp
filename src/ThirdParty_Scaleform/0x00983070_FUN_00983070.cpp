struct State { int a, b; unsigned char c; };
void __fastcall FUN_00980BF0(State*) throw();
struct Value { unsigned char tag; int pad[3]; ~Value() throw(); void FUN_00983480(const Value*) throw(); void FUN_00983360() throw(); };
inline Value::~Value() throw() { if (tag >= 5) FUN_00983360(); }
struct GASFnCall { virtual ~GASFnCall() throw(); int a,b; State state; int c,d,e; GASFnCall(Value*, int, void*, int, int) throw(); };
inline GASFnCall::~GASFnCall() throw() { FUN_00980BF0(&state); }
struct Wrapper { void* object; int unk4; void FUN_00980CD0(const GASFnCall&, int) throw(); };
struct Log { virtual void f0(); virtual bool f1(); };
void __cdecl FUN_009333D0(Log*, const char*);
struct Data { int pad[4]; Wrapper wrapper; };
struct Object { unsigned char tag; Data* data; };
__forceinline void invoke(Object* self, int zero, Value* value, int arg, void* log) { self->data->wrapper.FUN_00980CD0(GASFnCall(value, arg, log, 0, 0), zero); }
// Invokes the getter and copies its result, or logs a missing getter.
// FUNCTION: 0x00983070
bool __fastcall FUN_00983070(Object* self, void*, Log* log, int arg, Value* result) {
 if (self->tag == 9 && log) {
  if (self->data->wrapper.object) {
   Value value; value.tag = 0;
   invoke(self, 0, &value, arg, log);
   result->FUN_00983480(&value);
   return true;
  }
  if (log->f1()) FUN_009333D0(log, "Error: getter method is null.");
 }
 return false;
}



