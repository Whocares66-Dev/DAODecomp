struct RefObj { char* unk0; int pad[2]; int unkC; void FUN_009802B0(); };
struct Owner { RefObj* p; void FUN_009807E0(const char*);  };
struct Value { unsigned char type; char pad[3]; RefObj* value; };
void __fastcall FUN_00983360(Value*);
struct Ime;
struct ImeVtable { void* pad[2]; const char* (__thiscall *getConversionMode)(Ime*); };
struct ImeRelease { void* unused; void (__fastcall *release)(Ime*, int); };
struct Ime { ImeVtable* vtable; int unk4; ImeRelease* unk8; };
struct State { virtual void f0(); virtual void f1(); virtual void f2(); virtual Ime* get(int); };
struct Context { int pad[4]; State state; };
Context* __fastcall FUN_00930D10(char*);
struct StringManager { RefObj* FUN_00980310(const char*, int, int); };
struct Environment { char pad[0x23c]; StringManager strings; };
struct Movie { char pad[0x78]; Environment* env; };
struct Args { int unk0; Value* result; int pad[4]; Movie* context; };
__forceinline RefObj* makeString(Environment* e, const char* t) { return (e->strings).FUN_00980310(t, 7, 0); }
class GASImeCtorFunction { public: static void getConversionMode(Args*); };
// FUNCTION: 0x009CAC90
void GASImeCtorFunction::getConversionMode(Args* args) {
 if (args->context) {
  Context* context = FUN_00930D10((char*)args->context);
  State* state = &context->state;
  Ime* ime = state->get(0x1a);
  Owner s; s.p = makeString(args->context->env, "UNKNOWN"); ++s.p->unkC;
  if (ime) s.FUN_009807E0(ime->vtable->getConversionMode(ime));
  Value* result = args->result;
  if (result->type >= 5) FUN_00983360(result);
  result->type = 5; result->value = s.p; ++s.p->unkC;
  RefObj* q = s.p; if (--q->unkC == 0) q->FUN_009802B0();
  if (ime) ime->unk8->release(ime, 0);
 }
}


